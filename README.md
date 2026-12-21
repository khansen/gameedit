# NES Game Editor

Open `gameedit32.bpr` to explore the area, macro and palette editors.
The main project preserves the 2002 version from `borland/cbuilder3/projects/gameedit`.
Its `nga-format.txt` describes the original layout with two bytes per
object and room for 16 objects per screen. Use copies of your own data.

## The 2003 variant

The later project in `e/borland/cbuilder3/projects/gameedit` adds a warp
properties dialog. It reserves four bytes per object in memory and
stores up to eight objects per screen. Types 2 and 3 carry two extra
bytes on disk. Keep files from the two versions separate.

`variants/2003/` holds the 11 new or differently sized source, project
and form files. To inspect the later version, export the original import
to a scratch directory and copy these files over the root files there.
Files with matching names and sizes were left online, so this is a
reconstruction. The sample maps, graphics and palettes were omitted.

The [original import](https://github.com/khansen/gameedit/tree/f22a54b26374683df9f321f8f4cad229ccd8aea9)
keeps the project, sources, binary forms and resource file byte for byte.
The Windows project uses Borland C++Builder 3 and the VCL. Adjust the
local toolchain paths in the project file before building. Compiled
programs, routine IDE backups and external libraries are omitted.

## Portable tests

Use Make, Python 3 and a C++17 compiler on macOS or Linux.

```sh
make test
make sanitize
```

The tests check the project dependencies, binary form headers and event
handlers. They compile selected methods from the project sources with
test substitutes for platform APIs. The sanitizer build runs the same
tests with AddressSanitizer and UndefinedBehaviorSanitizer.

Tests cover room selection, object insertion and deletion, room capacity
and the 2003 warp dialog's byte conversions. Both project descriptions
and their form bindings are checked. The Windows application and the
full map file loader have not been exercised.
