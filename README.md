### UT2004 Native SDK for v3369

This SDK is based off officially published UT v432 headers by Epic and was adapted to match UT2004. It will only work for UT2004 v3369 and only for 32-bit Windows. UT2004 v3369 was build with MSVC 2003, and therefore it's best to use the same compiler for own libraries (while MSVC 2005 is likely to work, modern versions will not).

**This SDK will not work with OldUnreal patches.**

### Limitations

Only core classes are available. Object, Actor, Interaction and Volume. You may extend it by analysing the vtable of the class you want to add and using UScript code (with cpptext) to generate the header for the particular class. Class layout must match exactly or the game will likely crash.

### LDG Music Downloader

LDG Music Downloader mod is provided for a reference of native pakcage, including how to make it Anti-TCC friendly (up to 2009 version). This was used on LDG for clients to be able to get custom OGG files in custom maps until it became obsolete in OldUnreal version 3374.