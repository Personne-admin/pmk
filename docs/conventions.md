# Codebase conventions -- Draft v0.1

This document outlines the code conventions used throughout
the pmk codebase.

## Percpu symbol name convention

In all kernel translation units, of C++ or Assembler source
prefix all variables in the `.percpu` linker section with the
dollar symbol (`$`) in order to visually distinguish them from
non-cpulocal variables and prevent accidental non gs-relative
access.
