#!/bin/bash
KERNEL=${1-/home/lipari/Documents/corsi/2026-2027/ASEE/build/kvm/arch/x86/boot/bzImage}
SMP=${2-2}

kvm -smp $SMP -m 2G -boot c --enable-kvm \
    -kernel $KERNEL -append "root=/dev/sda1 console=ttyS0 rw" \
    -hda debian.qcow \
    -net user,hostfwd=tcp::10022-:22 -net nic

