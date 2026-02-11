# Copy OpenSSL DLLs next to your .exe so Qt can do HTTPS (Twilio SMS).
# Run this from the Project folder. Edit $ExeDir to match your build folder.

$ExeDir = ".\build-Project-Desktop_Qt_*-Debug\debug"
if (-not (Test-Path $ExeDir)) {
    $ExeDir = ".\build-Project-Desktop_Qt_*-Release\release"
}
if (-not (Test-Path $ExeDir)) {
    $ExeDir = ".\debug"
}
if (-not (Test-Path $ExeDir)) {
    $ExeDir = ".\release"
}

$resolved = Resolve-Path $ExeDir -ErrorAction SilentlyContinue
if (-not $resolved) {
    Write-Host "Build folder not found. Set ExeDir in this script to the folder containing your .exe"
    exit 1
}
$targetDir = $resolved.Path

# Common Qt/OpenSSL locations (adjust if your Qt is elsewhere)
$searchPaths = @(
    "$env:QTDIR\bin",
    "C:\Qt\*\Tools\OpenSSL_Win64\bin",
    "C:\Qt\*\Tools\OpenSSL\Win_x64\bin",
    "C:\Qt\*\5.*\msvc*\bin",
    "C:\Qt\*\6.*\msvc*\bin",
    "C:\Qt\*\5.*\mingw*\bin",
    "C:\Program Files\OpenSSL-Win64\bin",
    "C:\Program Files (x86)\OpenSSL-Win64\bin"
)

$dllNames = @(
    "libssl-3-x64.dll", "libcrypto-3-x64.dll",
    "libssl-1_1-x64.dll", "libcrypto-1_1-x64.dll",
    "libeay32.dll", "ssleay32.dll"
)

$copied = $false
foreach ($base in $searchPaths) {
    $dirs = Get-Item $base -ErrorAction SilentlyContinue
    if (-not $dirs) { continue }
    foreach ($d in @($dirs)) {
        $dir = if ($d -is [System.Array]) { $d[0].FullName } else { $d.FullName }
        foreach ($dll in $dllNames) {
            $src = Join-Path $dir $dll
            if (Test-Path $src) {
                Copy-Item $src -Destination $targetDir -Force
                Write-Host "Copied $dll to $targetDir"
                $copied = $true
            }
        }
        if ($copied) { break }
    }
    if ($copied) { break }
}

if (-not $copied) {
    Write-Host "No OpenSSL DLLs found. Copy them manually - see OPENSSL_DEPLOY.txt"
} else {
    Write-Host "Done. Run your app again."
}
