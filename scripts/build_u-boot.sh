cd $UBOOT_SOURCE_DIR

make ARCH=riscv CROSS_COMPILE=$CROSS_COMPILE qemu-riscv64_smode_defconfig
make ARCH=riscv CROSS_COMPILE=$CROSS_COMPILE -j$(nproc)

cp u-boot.bin $BUILD_DIR/u-boot.bin