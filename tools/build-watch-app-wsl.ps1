param(
    [string]$Distro = "Ubuntu",
    [string]$SdkEnv = "/usr/local/oecore-x86_64/environment-setup-armv7vehf-neon-oe-linux-gnueabi",
    [string]$ProjectPath = "/mnt/c/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/apps/watch-app"
)

$bashCommand = @"
source '$SdkEnv' &&
cd '$ProjectPath' &&
cmake -S . -B build &&
cmake --build build -j
"@

wsl.exe -d $Distro -e bash -lc $bashCommand
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
