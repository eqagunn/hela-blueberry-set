# Building and checking Hela - Blueberry Set

Build on Linux x86-64 with GCC and G++ 14, GNU binutils 2.44 including i386pep, Python 3, awk and sed. Run from this directory.

```sh
sh build.sh
sh check.sh
python3 package.py
```

The build itself needs no game files. For the optional check, set HELA_EXE to the supported Hela-Win64-Shipping.exe path, or put it in ../in. To include world fixtures use `sh check.sh before-added.sav added.sav removed.sav` with the original 138, 139 and 139 layer samples. No saves or game binaries are distributed. The checks read inputs without modifying them.

- plugin.cpp implements the C++17 plugin, including profile synchronization, outfit and layer filtering, menu lookup, configuration and hook installation. hooks.S contains game-specific adapters. Keep its state constants synchronized with the C++ State layout.
- generate.py converts signatures.txt and the default INI into build inputs. scanner.hpp locates unique matches in the executable code section and checks derived destinations. Review field offsets and instruction boundaries when supporting new builds.
- build.sh assembles the compiler output and adapters into one object using the Microsoft x64 ABI. version.py writes VERSIONINFO and updates the PE checksum. The linker omits timestamps. Intermediate files including a disposable import stub are in build/. Never install the stub.
- test.c maps the built ASI and uses the supplied executable as a signature fixture with simulated Windows and game calls. Its PE loader assumes the current single state relocation and import ordering. Check these assumptions after any toolchain or API change. The tests exercise hook installation, conflicts, rollback, outfits, signature relocation, create-only INI generation and session-only notification retries. They cannot establish actual game timing, rendering or disk persistence.
- package.py generates deterministic archives under dist/. Only the release archive goes to players.

## Release verification

Run the checks, then test in Hela with a backed-up profile. Verify a fresh unlock, one announcement after eligibility in the same session, loss of a pending announcement on restart before eligibility, a second load with no repeat, and complete and mixed outfit removal. Save and reload a previously decorated world. Check the menu with both button settings. Verify the default menu remains unchanged. The installation targets startup only. The build does not provide x64 exception unwind metadata for its custom assembly frames.
