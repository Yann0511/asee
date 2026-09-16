#!/bin/bash
KERNEL=${1-/home/yann.olou/M2/build/kvm/arch/x86/boot/bzImage}
SMP=${2-2}

qemu-system-x86_64 -smp $SMP -m 2G -boot c -enable-kvm \
    -kernel $KERNEL -append "root=/dev/sda1 console=ttyS0 rw" \
    -hda /home/yann.olou/Téléchargements/debian.qcow \
    -net user,hostfwd=tcp::10022-:22 -net nic

