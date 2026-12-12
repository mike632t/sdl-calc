<a id="top"></a>
<!--
[![flathub](https://img.shields.io/flathub/v/io.github.mike632t.sdl-calc)](https://flathub.org/en-GB/apps/io.github.mike632t.x11-calc)
[![latest packaged version(s)](https://repology.org/badge/latest-versions/sdl-calc.svg)](https://repology.org/project/x11-calc/versions)

![Stars](https://img.shields.io/github/stars/mike632t/sdl-calc)
-->
## sdl-calc - Yet another RPN calculator!

A 'fork' of [x11-calc](https://github.com/mike632t/x11-calc).

Uses [Simple DirectMedia Layer](https://libsdl.org) (SDL) instead of X11, which (in theory) should
make it possible to produce binaries for Android, Windows , MacOS and even
a web page (using WebAssembly).

Includes emulators for the HP35, HP80, HP45, HP70, HP55, HP21, HP22,  HP25,
HP25C, HP27, HP29C, HP31E, HP32E, HP33E, HP33C, HP34C, HP37E, HP38C, HP38E,
HP10, HP67, HP10C, HP11C, HP12C,  HP15C, and HP16C calculators.

Use  of any language extensions or non standard language features has  been
avoided in order to try to make the code as portable as possible.
<!--
 ![HP27](./img/x11-calc-27.png) ![HP33](./img/x11-calc-33c.png) ![HP67](./img/x11-calc-67-diag-a.png)

 ![HP11](./img/x11-calc-11c.png) ![HP12](./img/x11-calc-12c.png)
-->

### Contents <sup><sup>[Back to Top](#top)</sup></sup>

- [Changes](#changes)

- [Building](#obtaining)

- [Tested Systems](#tested)

- [User Guide](./GUIDE.md#top)

- [Known issues](#issues)

- [Acknowledgements](#acknowledgements)

- [Submitting a problem report](#problems)
<!--
- [More screenshots](./img/#top)
-->

<a id="changes"></a>
### Changes <sup><sup>[Back to Top](#top)</sup></sup>

Details of the latest/important changes.

08 Dec 26  (0.27.0253)

   - Initial release

<a id="obtaining"></a>
### Building from the source <sup><sup>[Back to Top](#top)</sup></sup>

#### Prerequisites

If you want to compile the emulators from the source code yourself then the
following packages must be installed.

   - Alpine   : gcc | clang | tcc make sdl2-dev sdl2_ttf-dev [gtk+3.0-dev]

   - Debian   : gcc | clang | tcc make libc6-dev libsdl2-dev libsdl2-ttf-dev [libgtk-3-dev | libgtk2.0-dev]

   - Fedora   : gcc | clang make glibc-devel SDL2-devel SDL2_ttf-devel [gtk3-devel]

   - Gentoo   : gcc make sys-libs/glibc media-libs/libsdl2 media-libs/sdl2-ttf [x11-libs/gtk+]

   - MacOS    : clang sdl2 sdl2_ttf sdl2_image pkg-config font-dejavu[gtk+3]

   - Mint     : gcc | clang | tcc make libc6-dev libsdl2-dev libsdl2-ttf-dev [libgtk-3-dev | libgtk2.0-dev]

   - NetBSD   : clang | gcc pmake SDL2 SDL2_ttf [gtk3+]

   - SUSE     : gcc | clang make libSDL2-devel libSDL2_ttf-devel [gtk3-devel]

   - Ubuntu   : gcc | clang make libc6-dev libsdl2-dev libsdl2-ttf-dev [libgtk-3-dev]

   - Windows 11 + WSL2 : gcc make libc6-dev libsdl2-dev libsdl2-ttf-dev [libgtk-3-dev]

When all the prerequisites are available, you should be able to compile the
application using make (or gmake).

Note - GTK is an optional dependency and is only required to allow users to
load or save programs.  The emulator will still compile but without the GTK
libraries  the ability to right click on the application window and load or
save  programs won't be available.

#### Compiling (Linux)

To  build the emulators check that you have all the [prerequisites](#Prerequisites) installed
then download the source code from github and unzip it (this will create  a
new directory automatically).

```
$ wget https://github.com/mike632t/x11-calc/archive/refs/heads/stable.zip
$ unzip stable.zip
```
Then change directory to the new folder.
```
$ cd x11-calc-stable
```
To compile all the emulators you just need to invoke make.
```
$ make clean; make all
```
You can also compile an emulator by specifying the model number.
```
$ make hp67
```
To build a version with support for a different locale specify the language
before invoking make.  (This only changes the message text displayed by the
emulator on the console not they way it behaves).
```
LANG=pt_BR make clean hp21
```
By default the executable files will be created in the `bin` directory.
```
$ bin/x11-calc-67
x11-calc-67: Version 0.19.0198 [Commit Id : 751ab27] gcc version 8.3.0 19 Oct 25 20:51:51
ROM Size: 8192 words
Loading '/home/system/.local/share/x11-calc/x11-calc-67.dat'
```
OR
```
$ bin/x11-calc
```
If more than one C compiler is installed or if gcc is not available you can
specify which one to use from the command line.
```
$ make CC=clang hp11c

$ make CC=tcc
```

#### Compiling (MacOS)

Clone the repository if using `git` or download using `wget` and extract using
`unzip`.
```
git clone git@github.com:mike632t/sdl-calc.git
```
```
$ wget https://github.com/mike632t/x11-calc/archive/refs/heads/stable.zip
$ unzip stable.zip
```
Then change directory to the new folder.
```
$ cd x11-calc-stable
```
Install missing dependencies.
```
$ brew install SDL2
$ brew install SDL2_image
$ brew install SDL2_ttf
$ brew install gtk+3
$ brew install pkg-config
$ brew install --cask font-dejavu
```
Copy font
```
$ sudo cp /Users/<username>/Library/Fonts/DejaVuSans-Bold.ttf /Library/Fonts
```
To compile all the emulators use make.
```
$ CPATH="$(brew --prefix)/include" make all
```
The executable files will be in the `bin` folder.
```
$ bin/sdl-calc-15c
```

#### Installing

After  the compilation is complete you can use the makefile to install  the
emulators locally.

By default the installer will use `$HOME/.local` if it exists, but it is
possible to specify another directory by setting the directory `prefix`.
```
$ make install

OR

$ make install prefix=/usr
```
The makefile also supports staged installs in a custom directory defined by
DESTDIR.
```
make DESTDIR=/tmp/staging install
```

<a id="tested"></a>
### Tested Systems<sup><sup>[Back to Top](#top)</sup></sup>

The application has been tested successfully on the following systems (with
the version that was tested shown in brackets).

   - Debian 12 (Bookworm), gcc 12.2.0, i686 + x86_64 + arm64  (0.27.0259)

   - Debian 10 (Buster), gcc 8.3.0, x86_64  (0.27.0253)
   
   - MacOS 26.6.2 (Tahoe), clang 17.0.0  (0.27.0259)
   
   - RaspiOS 13 (Trixie), gcc 14.2.0, arm64  (0.27.0259)

<a id="acknowledgements"></a>
### Acknowledgements <sup><sup>[Back to Top](#top)</sup></sup>

There are almost certainly some names I've missed off this list but without
the  help and encouragement from members of the calculator community it  is
unlikely that this project would have happened at all or that I would  have
managed to get as far as I have.

- `Teenix` for convincing me that it was possible in the first place.

   Though he omitted to warn that the once I got one working I would get an
   overwhelming urge to add as many many models as possible (including some
   I didn't think were possible!)

- `Teenix`  and `Panamatik` for their excellent emulators from which I  was
   able to figure out most of what should happen when each  instruction  is
   is executed.

- `Agarza` for providing the details of the voyager display mapping.

- `Macmpi` for completely rewriting the make files and maintaining backward
   compatibility with Tru64 UNIX while doing so!

- `Agarza` and `Martin HEPPERLE` for helping to translate the help text.

- `Brouhaha` for taking the time to explain the workings of various models.

- `Thomas KLEMM` for his testing and debugging efforts on MacOS.

- `Mark SHIN` for testing on MacOS.

- `Jonakeys` for getting the emulators working on FreeBSD.

- `Quozl` for helping with double buffering display changes.

- `Kjellc` for adding support for the HP67 card reader.

- `Vttoth` for allowing me to include some of his example programs.

- `Kjellc` for translating the help text (into Swedish).

<a id="issues"></a>
### Known Issues <sup><sup>[Back to Top](#top)</sup></sup>

- The timer on the HP55 isn't very accurate (no crystal oscillator!)
- HP67 has continuous memory by default.  
- The HP 15C keyboard test is successful but it does not pass self-test.
- When  using a keyboard shortcut that uses the shift key if the shift  key 
  is released first it will cause the associated button to stick down.
- The  emulator will run on a Raspberry Pi 3 but only if you don't zoom  in 
  too much!

### Help Wanted<sup><sup>[Back to Top](#top)</sup></sup>

- The HP15C fails the self test, but I cant quite work out why. 

- The details of the display mapping for the HP41C. 

<a id="problems"></a>
### Problem Reports <sup><sup>[Back to Top](#top)</sup></sup>

If  you encounter an issue or have suggestions for future changes to  these
emulators, then please create a new [issue](https://github.com/mike632t/x11-calc/issues).

Your problem report should contain:

- The output from `sh-get-environment.sh`;

- The commit ID;

- A description of the problem.

Thank you.
