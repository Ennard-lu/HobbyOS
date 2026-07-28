fail_with () {
	echo $1
	exit -1
}

cd $OPENSBI_SOURCE_DIR || fail_with "fail to enter opensbi"

make CROSS_COMPILE=$CROSS_COMPILE \
     PLATFORM=generic \
     FW_JUMP=y \
     FW_JUMP_ADDR=0x80200000 \
     FW_JUMP_FDT_ADDR=0x82200000

cp build/platform/generic/firmware/fw_jump.bin $BUILD_DIR/opensbi.bin
