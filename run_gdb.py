#!/usr/bin/env python3

# from pwn import *
from pwnlib.tubes.process import process
from pwnlib import gdb
import os

# -s -S -nographic
# -s -S -display none -d int -no-shutdown -no-reboot -monitor stdio
qemu_process = process(
    ["make", "run"], ignore_environ=False, env={"QEMUFLAGS": "-s -S -nographic"}
)

gdbscript = """
set kernel-vmmap none

tb kmain
c
"""
kernel_path = os.path.abspath("./kernel/bin/kernel")
gdb_process = gdb.attach(("127.0.0.1", 1234), exe=kernel_path, gdbscript=gdbscript)

qemu_process.interactive()
