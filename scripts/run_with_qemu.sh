#!/bin/bash

QEMU=qemu-system-riscv64
MACH=virt
MEMORY=2G
SMP=4

BUILD_DIR=build

OPENSBI=opensbi.bin
UBOOT=u-boot.bin

DISK=disk.img

NETDEV="user,id=net0,hostfwd=tcp::2222-:22,hostfwd=tcp::8080-:80"
NETDEVICE="virtio-net-device,netdev=net0"

${QEMU} \
    -M ${MACH} \
    -m ${MEMORY} \
    -smp ${SMP} \
    -nographic \
    -bios ${OPENSBI} \
    -kernel ${UBOOT} \
    -drive file=${DISK},format=raw,if=none,id=drive0 \
    -device virtio-blk-device,drive=drive0\
    -drive file=uboot-env.img,format=raw,if=pflash,unit=1\
    -netdev ${NETDEV} \
    -device ${NETDEVICE} \
