def interleave(even_file, odd_file, out_file):
    even = open(even_file, "rb").read()
    odd  = open(odd_file, "rb").read()

    assert len(even) == len(odd)

    out = bytearray()
    for e, o in zip(even, odd):
        out.append(e)
        out.append(o)

    open(out_file, "wb").write(out)

# Correct usage:
#interleave("u-7_rev.2_8-14-86.u7.bin",  "u-8_rev.2_8-14-86.u8.bin",  "u7_8.bin")
#interleave("u-17_rev.2_8-14-86.u17.bin", "u-18_rev.2_8-14-86.u18.bin", "u17_18.bin")

# from mame:
#	ROM_REGION( 0x40000, "sg:cpu", 0 )  /* 256k for the Sounds Good board */
	#ROM_LOAD16_BYTE( "u-7_rev.2_8-14-86.u7",   0x00000, 0x8000, CRC(cffd7fa5) SHA1(7c5cecce1d428f847fea37d53eb09c6f62055c6f) )  /* these are Revision 2 sound ROMs */
	#ROM_LOAD16_BYTE( "u-17_rev.2_8-14-86.u17", 0x00001, 0x8000, CRC(e92c596b) SHA1(4e2d87398f2e7b637cbad6cb16d832dfa8f8288c) )
	#ROM_LOAD16_BYTE( "u-8_rev.2_8-14-86.u8",   0x10000, 0x8000, CRC(11f787e4) SHA1(1fa195bf9169608099d17be5801738a4e17bec3d) )
	#ROM_LOAD16_BYTE( "u-18_rev.2_8-14-86.u18", 0x10001, 0x8000, CRC(6b8bf5e1) SHA1(aa8c0260dcd19a795bfc23197cd87348a685d20b) )


interleave("u-7_rev.2_8-14-86.u7.bin",  "u-17_rev.2_8-14-86.u17.bin",  "u7_17.bin")
interleave("u-8_rev.2_8-14-86.u8.bin", "u-18_rev.2_8-14-86.u18.bin", "u8_18.bin")