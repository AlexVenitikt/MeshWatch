param(
    [string]$User = "ceres",
    [string]$DeviceHost = "192.168.2.109",
    [string]$RemoteBinaryName = "meshwatch-watch-app",
    [string]$UnitName = "meshwatch-watch-app"
)

$target = "$User@$DeviceHost"
ssh -n -o StrictHostKeyChecking=accept-new $target "systemctl --user stop '$UnitName'.service >/dev/null 2>&1 || true; killall '$RemoteBinaryName' >/dev/null 2>&1 || true; pidof '$RemoteBinaryName' || true"
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
