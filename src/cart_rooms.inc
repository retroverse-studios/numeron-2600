; The kit's table of rooms: the sums, the menu and reading after them, the title, two people, the two halves of a name, and the QR code.
; After them, how it works.
RoomSlice  .byte SL_MENU, SL_REPORT, SL_TITLE, SL_MATCH, SL_NAME, SL_NAME2, SL_QR, SL_HOW
RoomInitLo .byte <(NuInit-1), <(NuInit-1), <(NuInit-1), <(NuInit-1), <(NuInit-1), <(NuInit-1), <(NuInit-1), <(HowInit-1)
RoomInitHi .byte >(NuInit-1), >(NuInit-1), >(NuInit-1), >(NuInit-1), >(NuInit-1), >(NuInit-1), >(NuInit-1), >(HowInit-1)
RoomWorkLo .byte <(NuWork-1), <(RpWork-1), <(TiWork-1), <(MtWork-1), <(NmWork-1), <(NmWork-1), <(QrWork-1), <(HowWork-1)
RoomWorkHi .byte >(NuWork-1), >(RpWork-1), >(TiWork-1), >(MtWork-1), >(NmWork-1), >(NmWork-1), >(QrWork-1), >(HowWork-1)
RoomKernLo .byte <(NuKernel-1), <(NuKernel-1), <(NuKernel-1), <(NuKernel-1), <(NuKernel-1), <(NuKernel-1), <(QrKernel-1), <(HowKernel-1)
RoomKernHi .byte >(NuKernel-1), >(NuKernel-1), >(NuKernel-1), >(NuKernel-1), >(NuKernel-1), >(NuKernel-1), >(QrKernel-1), >(HowKernel-1)
