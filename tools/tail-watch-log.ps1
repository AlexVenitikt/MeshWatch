param(
    [string]$User = "ceres",
    [string]$DeviceHost = "192.168.2.109",
    [string]$RemoteLog = "/home/ceres/meshwatch/meshwatch-watch-app.log"
)

$target = "$User@$DeviceHost"
ssh -n -o StrictHostKeyChecking=accept-new $target "test -f '$RemoteLog' && tail -n 120 '$RemoteLog' || echo 'Log file not found: $RemoteLog'"
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
