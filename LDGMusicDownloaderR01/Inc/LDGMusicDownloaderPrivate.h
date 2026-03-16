/*===========================================================================
    LDG Music Downloader private header file
===========================================================================*/

#ifndef LDGMUSICDOWNLOADERPRIVATE_H
#define LDGMUSICDOWNLOADERPRIVATE_H

/*----------------------------------------------------------------------------
	API.
----------------------------------------------------------------------------*/

extern "C" {
    void RegisterNamesLDGMusicDownloader(void);
}

/*-----------------------------------------------------------------------------
	Includes.
-----------------------------------------------------------------------------*/

#include "Engine.h"
#include "LDGMusicDownloaderR01Classes.h"

#if __STATIC_LINK
#define NAMES_ONLY
#define NATIVE_DEFS_ONLY
#define AUTOGENERATE_NAME(name)
#define AUTOGENERATE_FUNCTION(cls,idx,name)
#include "LDGMusicDownloaderR01Classes.h"
#undef AUTOGENERATE_FUNCTION
#undef AUTOGENERATE_NAME
#undef NATIVE_DEFS_ONLY
#undef NAMES_ONLY
#endif

#endif

/*-----------------------------------------------------------------------------
	The End.
-----------------------------------------------------------------------------*/
