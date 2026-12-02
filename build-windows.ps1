param([string]$ZigPath)

$ErrorActionPreference = 'Stop'
$projectRoot = $PSScriptRoot
$gameVersion = ([IO.File]::ReadAllText((Join-Path $projectRoot 'VERSION'))).Trim()
if ($gameVersion -notmatch '^\d+\.\d+(\.\d+)?$') { throw 'Invalid game version.' }
$releaseName = 'The_Gra_' + $gameVersion + '_Windows'
$toolsDirectory = Join-Path $projectRoot '.tools'
$version = '0.13.0'
$archiveName = "zig-windows-x86_64-$version"
$expectedHash = 'd859994725ef9402381e557c60bb57497215682e355204d754ee3df75ee3c158'

if (-not $ZigPath) {
    $ZigPath = Join-Path $toolsDirectory "$archiveName\zig.exe"
    if (-not (Test-Path -LiteralPath $ZigPath)) {
        New-Item -ItemType Directory -Force -Path $toolsDirectory | Out-Null
        $archivePath = Join-Path $toolsDirectory "$archiveName.zip"
        Write-Host 'Downloading the portable compiler from ziglang.org...'
        Invoke-WebRequest -Uri "https://ziglang.org/download/$version/$archiveName.zip" -OutFile $archivePath
        if ((Get-FileHash -LiteralPath $archivePath -Algorithm SHA256).Hash -ne $expectedHash) {
            throw 'The compiler archive checksum does not match.'
        }
        Expand-Archive -LiteralPath $archivePath -DestinationPath $toolsDirectory -Force
    }
}

$oldGlobalCache = $env:ZIG_GLOBAL_CACHE_DIR
$oldLocalCache = $env:ZIG_LOCAL_CACHE_DIR
Push-Location $projectRoot
try {
    $env:ZIG_GLOBAL_CACHE_DIR = Join-Path $toolsDirectory 'zig-cache'
    $env:ZIG_LOCAL_CACHE_DIR = Join-Path $toolsDirectory 'local-cache'
    $buildDirectory = Join-Path $toolsDirectory 'build'
    New-Item -ItemType Directory -Force -Path $buildDirectory | Out-Null
    $builtExecutable = Join-Path $buildDirectory 'gra.exe'
    & $ZigPath c++ windows/entry.cpp -std=c++17 -O2 -target x86_64-windows-gnu '-Wl,--subsystem,windows' -static -s -lgdi32 -luser32 -o $builtExecutable
    if ($LASTEXITCODE -ne 0) { throw 'Compilation failed.' }
    $gameExecutable = Join-Path $projectRoot 'gra.exe'
    try {
        Copy-Item -LiteralPath $builtExecutable -Destination $gameExecutable -Force -ErrorAction Stop
    } catch {
        # A running game locks its binary. Preserve it and install the new one
        # without terminating the player's current playthrough.
        $backupExecutable = Join-Path $buildDirectory ('previous-' + [guid]::NewGuid().ToString('N') + '.exe')
        Move-Item -LiteralPath $gameExecutable -Destination $backupExecutable -ErrorAction Stop
        Copy-Item -LiteralPath $builtExecutable -Destination $gameExecutable -ErrorAction Stop
    }
    $releaseDirectory = Join-Path $projectRoot ('dist\' + $releaseName)
    New-Item -ItemType Directory -Force -Path $releaseDirectory | Out-Null
    Copy-Item -LiteralPath (Join-Path $projectRoot 'gra.exe') -Destination $releaseDirectory -Force
    Copy-Item -LiteralPath (Join-Path $projectRoot 'windows\CZYTAJ-MNIE.txt') -Destination $releaseDirectory -Force
    # Explicit allowlist: never package saves, test profiles or user data.
    $releaseFiles = @((Join-Path $releaseDirectory 'gra.exe'), (Join-Path $releaseDirectory 'CZYTAJ-MNIE.txt'))
    Compress-Archive -LiteralPath $releaseFiles -DestinationPath (Join-Path $projectRoot ('dist\' + $releaseName + '.zip')) -Force
    Write-Host ('Ready: gra.exe and dist\' + $releaseName + '.zip')
} finally {
    $env:ZIG_GLOBAL_CACHE_DIR = $oldGlobalCache
    $env:ZIG_LOCAL_CACHE_DIR = $oldLocalCache
    Pop-Location
}
