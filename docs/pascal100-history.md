# The history of the Digicomp Pascal-100

The Pascal-100 is a dual-processor CPU set for the S-100 bus. Digicomp Research of Ithaca, New
York, announced it in 1979 and sold it from 1980. This page gives its history and lists what
survives. For how the board works, see [`boards/digicomp-pascal100.md`](boards/digicomp-pascal100.md).

The searches for this page date from December 2026. The facts about Digicomp have links to
their sources. The text says so when a source is a later recollection, or when two sources do not agree.

## The company

New York State lists Digicomp Research Corporation with a first filing date of
[24 February 1975](https://data.ny.gov/resource/n9v6-gdp6.json?dos_id=363276). In the Pascal-100
years its address was Terrace Hill, Ithaca. It was not the same company as its neighbor, Ithaca
InterSystems. Mark Bodenstein of Digicomp made that point at the start of his
[1981 talk](#the-1981-talk).

An earlier Digicomp product was the DR-70, a computer for astrologers. Marcus Wigan, who visited
Digicomp in the early 1980s, [remembers](https://web.archive.org/web/20251014095713/http://mwigan.com/mrw/1-digicomp-dr-70-astrological-system.html)
a small group of Cornell engineers with David Lewis as the driving force. A 1979 announcement
of the Pascal-100 names [David Lewis](https://archive.org/details/InterfaceAge197910) as the contact.
He is also one of the three authors of the *Pascal-100 User's Manual*, with Steve Gaarder and Mark
Bodenstein.

## Timeline

| Date | Event | Source |
|---|---|---|
| August 1979 | Digicomp announces the Pascal-100 as one processor board, at $995. | [Creative Computing](https://archive.org/details/creativecomputing-1979-08), [Datamation](https://archive.org/details/bitsavers_datamation_42962065) |
| May/June 1980 | The product is now two boards, with a Z80. Pre-production sets cost $750. Shipments start "shortly". | [S-100 Microsystems](https://archive.org/details/v1n3_20230524) |
| August 1980 | The two-board set costs $1,485. | [Datamation](https://archive.org/details/bitsavers_datamation_33826785) |
| December 1980 | Digicomp advertises in BYTE. | [BYTE, p. 112](https://archive.org/details/byte-magazine-1980-12) |
| March 1981 | The second edition of the manual comes out. | [Internet Archive](https://archive.org/details/cpm-files) |
| April 1981 | Mark Bodenstein presents the board at the 6th West Coast Computer Faire. | [Recording](https://archive.org/details/camvchm_000126) |
| September 1981 | BYTE prints a benchmark result for the Pascal-100. | [BYTE](https://archive.org/details/byte-magazine-1981-09) |
| June 1982 | Digicomp has a new computer, the Delphi-100. | [Mini-Micro Systems](https://archive.org/details/bitsavers_MiniMicroS_169681180) |
| November 1982 | An advertisement offers the board set for $1,495, UCSD Pascal for $250, and a complete System-100. | [CP/M Review](https://archive.org/details/198211CPMReview) |
| July 1984 | A user group list still shows Digicomp as a supplier of the version III p-System, and of an Ada compiler. | [USUS News](https://archive.org/details/ucsd-p-system-users-society-1984-07) |

The 1979 announcements describe one board and do not mention a Z80. The change to two boards thus
seems to come between August 1979 and the middle of 1980. No source found so far explains it.

No source gives the number of board sets that Digicomp made.

## The 1981 talk

Mark Bodenstein edited the manual and adapted the UCSD operating system to the board. The Internet
Archive has a [recording of his talk](https://archive.org/details/camvchm_000126) from April 1981.
It starts on tape 1 side B at 28:00 and ends on tape 2 side A at 6:37. This summary comes from a
machine transcript.

**The goals.** Digicomp wanted the speed of the MicroEngine. It also wanted the S-100 bus, so that
an owner could select and change the other boards. The third goal was to work with many existing
S-100 boards.

**The reasons for the Z80.** Most S-100 owners already had CP/M and a working BIOS. Digicomp put
that BIOS into the Pascal boot image, so the owner did not write new drivers. The Z80 also handled
interrupts and block moves better. Digicomp saw only later that owners also wanted to keep their
Z80 software.

**The problems on the bus.** Neither processor matched the S-100 signals. The timing of the
MicroEngine was the closer of the two, which surprised the designers. The MicroEngine also uses
read-modify-write cycles, and the bus has no such cycle. The board divides each one into a read
and a write. With 8-bit memory, it divides each of those into two more. A state machine on the
board makes the bus signals for both processors.

**The plans.** Digicomp expected MicroEngine chips for Ada from Western Digital in the summer of
1981. It also planned RAM disks and more than one heap in the memory above 128K, and access to
CP/M files from Pascal. The sources do not show which of these plans Digicomp completed.

## Speed

The September 1981 issue of BYTE has a table of times for the Sieve of Eratosthenes. These are the
UCSD Pascal results nearest to the Pascal-100:

| System | Time (seconds) |
|---|---|
| Pascal-100 | 54.0 |
| Western Digital Pascal MicroEngine | 63.0 |
| Z80 | 239 |

In his talk, Bodenstein said that he knew of a coming article in which the Pascal-100 was faster
than Western Digital's own computer. He had no measurement of the I/O speed.

## After the Pascal-100

**System-100.** The [November 1982 advertisement](https://archive.org/details/198211CPMReview)
offers a complete computer for $5,895, and two 8-inch drives for $2,300. The computer has the
Pascal-100, 128K of memory, an 18-slot mainframe and a floppy disk controller. It also has the
MFIO-100, a Digicomp board with serial and parallel ports, interrupts, timers and a clock.

**Delphi-100.** [Mini-Micro Systems](https://archive.org/details/bitsavers_MiniMicroS_169681180)
describes an S-100 system with a 68000 and a Z80 that runs Ada. In June 1984,
[BYTE](https://archive.org/details/byte-magazine-1984-06) says that the Delphi-100 uses the
MicroEngine chips. The two descriptions do not agree. Marcus Wigan also remembers a 68000 processor
board from Digicomp, with TeleSoft Ada. Kermit-80 has a
[version for the Delphi-100](https://github.com/glitchwrks/kermit80).

## Two systems that survive

The searches found two Pascal-100 systems that still exist. The two owners expanded them in
different ways.

| | This project's system | Marcus Wigan's system |
|---|---|---|
| In use since | 1982 | About 1982-83 |
| Enclosure | A new S-100 enclosure with switching power supplies | An Ithaca InterSystems DPS-1 with a full front panel |
| Memory | 128K: one CompuPro RAM 23 | 384K: Digicomp, Ithaca InterSystems and Cromemco boards |
| Serial ports | CompuPro Interfacer 1 | Digicomp MFIO |
| Floppy controller | CompuPro Disk 1 | Ithaca InterSystems |
| Drives | A floppy drive emulator | Three 8-inch drives, double-sided and double-density |
| Clock | 3.0 MHz, measured in 2026 | 2.5 MHz, and often 3 MHz |
| Other processors | None | A DEC T11 board that runs RT-11, and an AMD 9511 floating-point chip |

### This project's system

This is the computer that the simulator copies. The [README](../README.md#why-the-name-pascal100)
tells how its owner came to build it. The [board document](boards/digicomp-pascal100.md#the-pascal-100-machine)
lists the boards that the simulator models.

Today, all its other boards are from CompuPro. It once had a 64K RAM 16, and an SSM IO4 board for a
printer and a modem. The owner changed the CP/M BIOS for this computer in 1982 and 1983. One check of the simulator used a program that this computer compiled in 1983. The simulator
made the same code file, byte for byte.

The manual and the disks on the [Internet Archive](https://archive.org/details/cpm-files) come from
this system. It still runs CP/M and UCSD Pascal.

### Marcus Wigan's system

Marcus Wigan, in Australia, describes this system on
[one page](https://web.archive.org/web/20260811105705/http://www.mwigan.com/mrw/8-wd-microengine.html)
and shows its boards on
[another](https://web.archive.org/web/20260511123031/http://mwigan.com/mrw/11-s-100-cards-inc-pascal-microengine-pascal-100.html).
The two pages do not agree on every detail. For example, the second page gives 325K of memory. The
table uses the first page.

UCSD Pascal uses the first 128K of memory. Tom Evans of Melbourne extended the Z80 BIOS to make
a RAM disk from the top 256K. All of UCSD Pascal can run from that disk. Digicomp planned a similar
RAM disk in 1981.

The T11 board has its own 64K of memory. It starts RT-11 from a CP/M disk and uses the Z80 for its
disk drives. Wigan thus counts four processors in one computer. The 9511 does not work now, because
other chips on its board failed.

Wigan confirmed in July 2010 that the system still ran. The first page dates from February 2015.
Wigan also has three prototype Western Digital Modular MicroEngines. GenSoft used them to develop
its Ada compiler. They are complete, but they do not work.

## What survives

| Item | Where | Notes |
|---|---|---|
| The manual, the CP/M disk and the UCSD Pascal disk from Digicomp | [Internet Archive](https://archive.org/details/cpm-files) | From [this project's system](#this-projects-system). No other public copy was found. |
| Photographs of a board set | [Marcus Wigan](https://web.archive.org/web/20260511123031/http://mwigan.com/mrw/11-s-100-cards-inc-pascal-microengine-pascal-100.html) | |
| The recording of the 1981 talk | [Internet Archive](https://archive.org/details/camvchm_000126) | From the Computer History Museum. |
| The paper of the talk | [*The Best of the Computer Faires*, vol. VI](https://archive.org/details/bestofcomputerfa0005jimc) | Loan only. Not read for this page. |
| Sources of UCSD Pascal release III | [Hans Otten](http://pascal.hansotten.com/ucsd-p-system/western-digital-micro-engine/) | Western Digital's release for the MicroEngine, not the Digicomp version. |
| MicroEngine manuals | [Bitsavers](http://bitsavers.org/pdf/westernDigital/WD90_Pascal_Microengine/) | |
| The MicroEngine microcode, read from the chips | [Eric Smith](https://web.archive.org/web/20240922134122/http://www.brouhaha.com/~eric/retrocomputing/wd/microengine/) | |

## What is still missing

- Manuals and disks for the System-100 and the Delphi-100.
- Manuals for the MFIO-100 and for Digicomp's memory boards.
- Manuals, disks and photographs of the one-board design from 1979, if Digicomp built it.
- The number of board sets that Digicomp made.

If you have any of these, or a Pascal-100, please
[open an issue](https://github.com/trgeuy/pascal100/issues).
