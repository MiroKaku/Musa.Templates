/*++

Module Name:

    public.h

Abstract:

    This module contains the common declarations shared by driver
    and user applications.

Environment:

    user and kernel

--*/

//
// Define an Interface Guid so that apps can find the device and talk to it.
//

DEFINE_GUID (GUID_DEVINTERFACE_MusaSamplesKMDFDriver,
    0xe1d75cc7,0xbce3,0x468e,0xad,0xa4,0xfb,0x83,0xff,0x72,0x20,0xcd);
// {e1d75cc7-bce3-468e-ada4-fb83ff7220cd}
