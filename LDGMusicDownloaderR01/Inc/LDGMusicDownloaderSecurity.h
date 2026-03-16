/*===========================================================================
    LDG Music Downloader security header file
===========================================================================*/

#ifndef LDGMUSICDOWNLOADESECURITY_H
#define LDGMUSICDOWNLOADESECURITY_H

class LDGMUSICDOWNLOADERR01_API ALDGMusicDownloaderSecurity : public ASecurity
{
public:
	virtual void PostBeginPlay();
	DECLARE_CLASS(ALDGMusicDownloaderSecurity,ASecurity,0,LDGMusicDownloader);
	ALDGMusicDownloaderSecurity();
};

void AttachLDGMusicDownloaderSecurity();
void DetachLDGMusicDownloaderSecurity();

#endif