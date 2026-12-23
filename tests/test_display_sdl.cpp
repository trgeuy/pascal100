//
// The SDL window back end (src/host/display_sdl.cpp), on SDL's "dummy" video driver: the real
// window code runs, and nothing appears on the screen. A build without SDL has nothing to test.
//
#include "test.h"

#ifdef PASCAL100_ENABLE_SDL

#include "host/display_sdl.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <string>

using namespace altair;

namespace {

// Call it before each SdlDisplay draws: the destructor of the one before calls SDL_Quit, which
// clears the hints, and SDL would then open real windows on the host's screen.
void useDummyDriver() {
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "software");
}

bool onDummyDriver() {
    const char* d = SDL_GetCurrentVideoDriver();
    return d && std::string(d) == "dummy";
}

int openWindows() {
    int          n = 0;
    SDL_Window** w = SDL_GetWindows(&n);
    SDL_free(w);
    return n;
}

// One frame, as a board draws it: every byte is `v`. False when the display refused a surface.
bool draw(SdlDisplay& d, Display::Owner who, const char* name, uint8_t v) {
    Surface* s = d.acquire(who, name, 64, 32, PixelFormat::Indexed8, 0);
    if (!s) return false;
    auto px = s->pixels();
    std::fill(px.begin(), px.end(), v);
    d.present(who, s);
    return true;
}

// Click the close box of the window whose title contains `name`.
bool clickClose(const char* name) {
    int          n     = 0;
    bool         found = false;
    SDL_Window** w     = SDL_GetWindows(&n);
    for (int i = 0; i < n; ++i) {
        if (std::string(SDL_GetWindowTitle(w[i])).find(name) == std::string::npos) continue;
        SDL_Event e{};
        e.type            = SDL_EVENT_WINDOW_CLOSE_REQUESTED;
        e.window.windowID = SDL_GetWindowID(w[i]);
        found             = SDL_PushEvent(&e);
    }
    SDL_free(w);
    return found;
}

}  // namespace

void test_display_sdl() {
    // "The window takes the focus" is the setting under which the back end does not change
    // this process's standing with the host's window system.
    const bool focusWas = Display::focusPolicy();
    Display::setFocusPolicy(true);

    int a = 0, b = 0;  // two boards: only their addresses matter

    SECTION("SDL: a window closed by DISPLAY CLOSE is back when the guest runs, with its last picture");
    {
        useDummyDriver();
        SdlDisplay d;
        if (!draw(d, &a, "still0", 7)) {
            CHECK(false, "precondition: the dummy video driver opens a window");
            Display::setFocusPolicy(focusWas);
            return;
        }
        CHECK(onDummyDriver(), "on the dummy driver");
        CHECK(openWindows() == 1, "the first frame opens the window");

        d.closeUntilRun();
        CHECK(!d.hasWindow() && openWindows() == 0, "DISPLAY CLOSE takes it away");
        CHECK(!draw(d, &a, "still0", 9), "and a frame drawn while it is shut is refused");
        CHECK(!d.hasWindow(), "so the window stays shut until the next run");

        // The board draws only when its picture changes, and this one does not change again.
        d.reopenClosed();
        CHECK(d.hasWindow() && openWindows() == 1, "the next run opens it, with no new frame");
        Surface* s = d.acquire(&a, "still0", 64, 32, PixelFormat::Indexed8, 0);
        CHECK(s && s->pixels()[0] == 7, "and it has the last picture that the board drew");
    }

    SECTION("SDL: a close box at the stopped prompt, then RUN");
    {
        useDummyDriver();
        SdlDisplay d;
        draw(d, &a, "still0", 7);
        CHECK(onDummyDriver(), "on the dummy driver");
        d.setRunning(false);
        CHECK(clickClose("still0"), "precondition: the close box is clicked");
        d.pollEvents();
        CHECK(d.takeQuitRequest(), "the click is reported");
        d.closeWindow();
        CHECK(!d.hasWindow(), "the window goes");
        d.setRunning(true);
        CHECK(d.hasWindow(), "RUN opens it again at once");
        d.closeWindow();
        CHECK(d.hasWindow(), "and the old click does not close it a second time");
    }

    SECTION("SDL: one of two windows closed while the guest runs stays shut");
    {
        useDummyDriver();
        SdlDisplay d;
        draw(d, &a, "tty1", 1);
        draw(d, &b, "tty2", 2);
        CHECK(onDummyDriver(), "on the dummy driver");
        d.setRunning(true);
        CHECK(clickClose("tty1"), "precondition: the close box of tty1 is clicked");
        d.pollEvents();
        CHECK(openWindows() == 1, "only tty1 goes");
        d.setRunning(false);
        d.setRunning(true);
        CHECK(openWindows() == 1, "a stop and a RUN do not bring it back");
        d.closeUntilRun();
        CHECK(openWindows() == 0, "DISPLAY CLOSE takes the other one");
        d.reopenClosed();
        CHECK(openWindows() == 1, "and the next run opens only that one");
        CHECK(!draw(d, &a, "tty1", 3) && draw(d, &b, "tty2", 4), "tty1 is still refused a window");
    }

    Display::setFocusPolicy(focusWas);
}

#else

void test_display_sdl() {}

#endif
