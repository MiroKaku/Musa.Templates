/*++

Module Name:

    public.h

Abstract:

    This module contains the common declarations shared by driver
    and user applications.

Environment:

    driver and application

--*/

//
// Define an Interface Guid so that apps can find the device and talk to it.
//

DEFINE_GUID (GUID_DEVINTERFACE_MusaSamplesUMDFDriver,
    0x3cf0fa5b,0xa70d,0x44f4,0xaa,0x7e,0xb6,0xf0,0x96,0x56,0x08,0x9b);
// {3cf0fa5b-a70d-44f4-aa7e-b6f09656089b}
