# Calc HedgehogInTheCPP

[![CMake](https://github.com/HedgehogInTheCPP/calc/actions/workflows/cmake.yml/badge.svg)](https://github.com/HedgehogInTheCPP/calc/actions/workflows/cmake.yml) [![Release](https://github.com/HedgehogInTheCPP/calc/actions/workflows/release.yml/badge.svg)](https://github.com/HedgehogInTheCPP/calc/actions/workflows/release.yml) [![CodeFactor](https://www.codefactor.io/repository/github/HedgehogInTheCPP/calc/badge)](https://www.codefactor.io/repository/github/HedgehogInTheCPP/calc)

Please give a star to this repo! 

The home of Calc is still here:

http://studio2000.xyz/txt/calc.shtml

This project uses libraries: 
* [fmtlib](https://github.com/fmtlib/fmt) - printing text, issues and oher data, including tests (also use Zmij internally but without full Zmij API).
* [zmij](https://github.com/vitaut/zmij) - printing 64 bit float: the result.
* [my fork of fast_float](https://github.com/HedgehogInTheCPP/fast_float) - reading 64 bit float from user input.
* GUI for this project is a small Dialog Based Application for Win32 API (HE_GUI_FRAMEWORK).

## DONE

* Correct native Windows builds available in release page.
* Correct native Linux builds available in release page (see TODO).
* Additional steps to make the application cross-platform.

## TODO

* Linux builds currently only for the build test because there is no GUI.
* Add Qt GUI for HE_GUI_FRAMEWORK for Linux and Android.

The project is currently in the moving stage from an old local SVN repo to GitHub (nope?) to the real OSS repo, because currently GitHub blame without a real reason and I can't iteract with https://github.com/vitaut/Zmij and with his profile. Why? I don't know, Github only show "You can't do it this time" and my star from the repo also disappear. I completely disapointed with Github and simply move to other hosting without all of this crippy corporate shit.

This is only my small pet project, that I additionally use for improving quality and performance in widely used libraries.

## SAST Tools

[PVS-Studio](https://pvs-studio.com/en/pvs-studio/?utm_source=website&utm_medium=github&utm_campaign=open_source) is a static analyzer for C, C++, C#, and Java code.
