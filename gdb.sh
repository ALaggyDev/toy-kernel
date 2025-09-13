#!/bin/sh

QEMUFLAGS="-s -S" make run &
gdb -x gdbscript kernel/bin/kernel