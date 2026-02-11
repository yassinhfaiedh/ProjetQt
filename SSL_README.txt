================================================================================
Why you saw "QSslSocket: cannot call unresolved function..." and SMS didn't work
================================================================================

Qt uses OpenSSL to do HTTPS. On Windows, OpenSSL is not part of Qt — it is
loaded from two DLLs that must be next to your .exe when the app runs:

  - libssl-1_1-x64.dll  (or libeay32.dll on older setups)
  - libcrypto-1_1-x64.dll (or ssleay32.dll)

If those DLLs are missing:
  - Qt prints: "cannot call unresolved function SSL_CTX_new", "SSL_library_init", etc.
  - Any HTTPS request (like Twilio SMS) fails, so no SMS is sent.

What we did to fix it
---------------------
1. Your app now uses only Qt SSL (QNetworkAccessManager) for Twilio — no WinHTTP.

2. The build runs "copy_openssl.bat" after each build. It copies the OpenSSL
   DLLs from your Qt installation into the folder where your .exe is, so when
   you run the app the DLLs are there and SSL works.

3. If your Qt is installed in a standard place (e.g. C:\Qt\5.15.2\...), the
   script finds the DLLs in the Qt "bin" folder or in Qt\Tools\OpenSSL_Win64\bin.

If you still get the error after building
-----------------------------------------
- Build the project once in Qt Creator (the post-build step will run).
- If the DLLs were not copied (e.g. your Qt is in a custom path), copy them
  by hand:
  1. Find your Qt install (e.g. C:\Qt\5.15.2\msvc2019_64\bin or
     C:\Qt\Tools\OpenSSL_Win64\bin).
  2. Copy libssl-1_1-x64.dll and libcrypto-1_1-x64.dll from there into the
     folder where Project.exe is (e.g. build-Project-...\debug or release).
  3. Run the app again — the SSL errors should stop and SMS should work.

================================================================================
