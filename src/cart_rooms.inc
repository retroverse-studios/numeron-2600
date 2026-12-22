; The kit's table of rooms: the sums, and the menu and reading after them.
RoomSlice  .byte SL_MENU, SL_REPORT
RoomInitLo .byte <(NuInit-1), <(NuInit-1)
RoomInitHi .byte >(NuInit-1), >(NuInit-1)
RoomWorkLo .byte <(NuWork-1), <(RpWork-1)
RoomWorkHi .byte >(NuWork-1), >(RpWork-1)
RoomKernLo .byte <(NuKernel-1), <(NuKernel-1)
RoomKernHi .byte >(NuKernel-1), >(NuKernel-1)
