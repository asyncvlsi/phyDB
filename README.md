# PhyDB
[![CircleCI](https://circleci.com/gh/asyncvlsi/phyDB.svg?style=svg)](https://circleci.com/gh/asyncvlsi/phyDB)

### Recommended toolchain
* Ubuntu 20.04
* CMake, version >= 3.16.3
* GNU Compiler Collection (GCC), version >= 9.3.0

### Pre-requisite libraries
* Si2 LEF/DEF parser, a mirror can be found [here](https://github.com/asyncvlsi/lefdef).
* [ACT](https://github.com/asyncvlsi/act): environment variable `ACT_HOME` determines the installation destination of this package, and contains some optional libraries.

PhyDB does not directly depend on Boost libraries. If timing support is enabled
through Galois, Boost headers may still be required by Galois public headers.

### Clone, compile, and install
    $ git clone https://github.com/asyncvlsi/phyDB.git
    $ cd phyDB/
    $ mkdir build
    $ cd build
    $ cmake ..
    $ make
    $ make install
this will create a folder `phydb` under folder `$ACT_HOME/include`, and a static library `libphydb.a` under folder `$ACT_HOME/lib`.

### Build and test isolation

Each build directory owns its generated timing header, libraries and programs.
Pass `-DPHYDB_ENABLE_GALOIS=OFF` for a parser-only build or let CMake detect
timing support. Use `-DBUILD_TESTING=OFF` to omit tests and example programs.
Run `ctest --output-on-failure` in the build directory. To stage an install
elsewhere, set `-DCMAKE_INSTALL_PREFIX` while keeping ACT_HOME for dependencies.

LEF and DEF file-open failures, Si2 reader errors and DEF output failures
raise `std::runtime_error`. Parsing populates the database incrementally.
After a parse failure discard that instance and load into a fresh one.
