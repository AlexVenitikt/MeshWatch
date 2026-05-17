param(
    [string]$User = "ceres",
    [string]$DeviceHost = "192.168.2.109"
)

$target = "$User@$DeviceHost"
ssh -n -o StrictHostKeyChecking=accept-new $target "hostname; uname -a; cat /etc/os-release"
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
