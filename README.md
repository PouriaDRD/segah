# Segah — سه‌گاه (security RC1 candidate)

This fork retains the original author attribution: Ayub Kokabi, [upstream](https://github.com/ayub-kokabi/segah).

This branch is an unverified security-hardening candidate. It intentionally builds only the portable application and not the original self-extracting installer. Do not use the upstream installer as a substitute for this build.

## Local validation

On a disposable Windows 11 x64 VM with Visual Studio Build Tools (Desktop development with C++ and Windows SDK), from a clean checkout:

```powershell
cmd.exe /d /c scripts\build-windows.cmd
```

The build runs URL and parser regression tests, then verifies PE hardening flags and writes SHA-256 to `build/secure-rc1/SHA256SUMS.txt`. It does not launch the application. No public binary is provided until runtime validation and redistribution permission are established. See [SECURITY-RC1.md](SECURITY-RC1.md).
