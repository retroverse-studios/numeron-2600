; The kit's table of rooms: this cartridge has one.
RoomSlice  .byte SL_MENU
RoomInitLo .byte <(NuInit-1)
RoomInitHi .byte >(NuInit-1)
RoomWorkLo .byte <(NuWork-1)
RoomWorkHi .byte >(NuWork-1)
RoomKernLo .byte <(NuKernel-1)
RoomKernHi .byte >(NuKernel-1)
