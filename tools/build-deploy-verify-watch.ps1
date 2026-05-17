param(
    [string]$Distro = "Ubuntu",
    [string]$SdkEnv = "/usr/local/oecore-x86_64/environment-setup-armv7vehf-neon-oe-linux-gnueabi",
    [string]$ProjectPath = "/mnt/c/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/apps/watch-app",
    [string]$User = "ceres",
    [string]$DeviceHost = "192.168.2.109",
    [string]$LocalBinary = "apps/watch-app/build/meshwatch-watch-app",
    [string]$RemoteDir = "/home/ceres/meshwatch",
    [string]$RemoteBinaryName = "meshwatch-watch-app"
)

$scriptRoot = Split-Path -Parent $MyInvocation.MyCommand.Path

& "$scriptRoot/build-watch-app-wsl.ps1" -Distro $Distro -SdkEnv $SdkEnv -ProjectPath $ProjectPath
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

& "$scriptRoot/verify-watch-device.ps1" -User $User -DeviceHost $DeviceHost
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

& "$scriptRoot/deploy-watch-app.ps1" -User $User -DeviceHost $DeviceHost -LocalBinary $LocalBinary -RemoteDir $RemoteDir -RemoteBinaryName $RemoteBinaryName
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
