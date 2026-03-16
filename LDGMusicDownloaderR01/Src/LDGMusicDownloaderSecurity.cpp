/*===========================================================================
    LDG Music Downloader Security Source File
===========================================================================*/

#include <windows.h>
#include "LDGMusicDownloaderPrivate.h"
#include "LDGMusicDownloaderSecurity.h"

DECLARE_NATIVE_TYPE(LDGMusicDownloaderR01, ALDGMusicDownloaderSecurity);
IMPLEMENT_CLASS(ALDGMusicDownloaderSecurity);

static DWORD originalAddress = 0;

ALDGMusicDownloaderSecurity::ALDGMusicDownloaderSecurity()
: ASecurity()
{

}

void ALDGMusicDownloaderSecurity::PostBeginPlay()
{
	static TCHAR* Symbol[] = {
		TEXT("O36044O"),
		TEXT("O38403O"),
		TEXT("O55298O"),
		TEXT("O40082O"),
		TEXT("O68899O"),
		TEXT("AllowedDllPackages")
	};

	static TCHAR* AntiTCCVersion[] = {
		TEXT("AntiTCC2009r6"),
		TEXT("AntiTCC2009r5"),
		TEXT("AntiTCC2009r4a"),
		TEXT("AntiTCC2009r3"),
		TEXT("AntiTCC2009r2"),
		TEXT("AntiTCC119Beta26") // Also for the older ones, since they are not acutally obfustaced
	};

	if (!appStrncmp(GetName(), TEXT("AntiTCCSecurity"), appStrlen(TEXT("AntiTCCSecurity"))))
	{
		UProperty* property = NULL;
		FString version = TEXT("");

		for (int i = 0; i < sizeof(Symbol) / sizeof(TCHAR*); i++)
		{
			property = FindField<UProperty>(GetClass(), Symbol[i]);
			if (property)
			{
				version = AntiTCCVersion[i];
				break;
			}
		}

		if (property)
		{
			// Get the original value
			FString	value = TEXT("");
			TCHAR temp[2048];
			property->ExportText(0, temp, (BYTE*)this, (BYTE*)this, PPF_Localized);
			value = temp;

			// Add our DLL to the array
			value = value.Left(value.Len() - 1) + TEXT(",LDGMusicDownloaderR01)");
			property->ImportText(*value, (BYTE*)this + property->Offset, PPF_Localized);

			GLog->Logf(TEXT("LDGMusicDownloaderSecurity initialized for %s!"), *version);
		}
		else
			GLog->Logf(TEXT("LDGMusicDownloaderSecurity not initialized!"));
	}

	AActor::PostBeginPlay();
}

static void RedirectVTableFunction(DWORD address, DWORD newValue)
{
    DWORD oldProtect, temp;

    VirtualProtect((LPVOID)address, sizeof(DWORD), PAGE_EXECUTE_READWRITE, &oldProtect);
    WriteProcessMemory(GetCurrentProcess(), (LPVOID)address, &newValue, sizeof(DWORD), NULL);
    VirtualProtect((LPVOID)address, sizeof(DWORD), oldProtect, &temp);
}

void AttachLDGMusicDownloaderSecurity()
{
	HMODULE engineDLL = GetModuleHandle(TEXT("Engine.dll"));
	if (engineDLL)
	{
		DWORD secVtable = (DWORD)GetProcAddress(engineDLL, "??_7ASecurity@@6B@");
		DWORD newAddress = (DWORD)GetProcAddress((HMODULE)hInstance, "?PostBeginPlay@ALDGMusicDownloaderSecurity@@UAEXXZ");

		if (secVtable && newAddress)
		{
			// Store the original address so that when we detach, we can restore it
			DWORD secPostBeginPlayVtable = secVtable + 0x124;
			originalAddress = *((DWORD*)secPostBeginPlayVtable);
			RedirectVTableFunction(secPostBeginPlayVtable, newAddress);
		}
	}
}

void DetachLDGMusicDownloaderSecurity()
{
	HMODULE engineDLL = GetModuleHandle(TEXT("Engine.dll"));
	if (engineDLL)
	{
		DWORD secVtable = (DWORD)GetProcAddress(engineDLL, "??_7ASecurity@@6B@");
		DWORD newAddress = (DWORD)GetProcAddress((HMODULE)hInstance, "?PostBeginPlay@ALDGMusicDownloaderSecurity@@UAEXXZ");

		if (secVtable && newAddress)
		{
			// Restore the original address
			DWORD secPostBeginPlayVtable = secVtable + 0x124;
			RedirectVTableFunction(secPostBeginPlayVtable, originalAddress);
		}
	}
}
