#!/usr/bin/env python3
from subprocess import *
from os import getenv
import os.path
import sys
from fnmatch import fnmatch
from glob import glob


cc = getenv("CC", default="cc").split()
arch = getenv("ARCH", default="")
cflags = getenv("CFLAGS", default="-O3").split()
srcdir= os.path.dirname(sys.argv[0])

for arg in sys.argv[1:]:
    if fnmatch(arg, "CC=*"): cc = arg[3:].split()
    elif fnmatch(arg, "ARCH=*"): arch = arg[5:]
    elif fnmatch(arg, "CFLAGS=*"): cflags = arg[7:].split()

if len(arch) == 0:
    mach = check_output(cc + ["-dumpmachine"], text=True)
    if fnmatch(mach, "arm-*") or fnmatch(mach, "armv*"): arch="arm"
    elif fnmatch(mach, "aarch64-*") or fnmatch(mach, "arm64-*"): arch="aarch64"
    elif fnmatch(mach, "i?86-*"): arch="i386"
    elif fnmatch(mach, "x86_64-*"): arch="x86_64"
    elif fnmatch(mach, "powerpc-*") or fnmatch(mach, "ppc-*"): arch="powerpc"
    elif fnmatch(mach, "powerpc64-*") or fnmatch(mach, "ppc64-*"): arch="powerpc64"
    else:
        print(f"Unknown machine {mach}", file=sys.stderr)
        sys.exit(1)

if not os.path.isdir(f"{srcdir}/arch/{arch}"):
    print(f"Unknown arch {arch}", file=sys.stderr)
    sys.exit(1)

cflags += [ "-D_XOPEN_SOURCE", "-nostdinc", "-isystem",f"{srcdir}/include", "-isystem",f"{srcdir}/arch/{arch}", "-I", f"{srcdir}/src/include", "-fno-stack-protector" ]

if not any(s.startswith("-O") for s in cflags): cflags.append("-O3")

def obj_file_name(srcfile):
    s = srcfile.removeprefix(f"{srcdir}/")
    s = s.removeprefix("src/")
    return f"obj/{s[:-2]}.o"

src = glob(f"{srcdir}/src/*/{arch}/*.[csS]")
for i in glob(f"{srcdir}/src/*/*.c"):
    d = os.path.dirname(i)
    bn = os.path.basename(i)[:-2]
    if not glob(f"{d}/{arch}/{bn}.[csS]"): src.append(i)

obj = list(map(obj_file_name, src))

with open("build.ninja", "w") as f:
    print(f"""rule cc
    command = {" ".join(cc + cflags)} -c -o $out -MD -MF $out.d $in
    depfile = $out.d

rule as
    command = {" ".join(cc + cflags)} -Wa,-noexecstack -c -o $out $in

rule ldr
    command = {" ".join(cc + cflags)} -r -o $out $in

rule ar
    command = rm -f $out && ar crs $out $in

build lib/crt1.o: ldr obj/crt/startc.o obj/crt/{arch}/start.o
build obj/crt/startc.o: cc {srcdir}/crt/startc.c
build obj/crt/{arch}/start.o: as {srcdir}/crt/{arch}/start.s

build lib/libc.a: ar {" ".join(obj)}""", file=f)

    for i in src:
        rule = "cc" if i[-2:] == ".c" else "as"
        print(f"build {obj_file_name(i)}: {rule} {i}", file=f)
