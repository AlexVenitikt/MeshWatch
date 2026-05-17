param(
    [string]$User = "ceres",
    [string]$DeviceHost = "192.168.2.109"
)

$target = "$User@$DeviceHost"
ssh -n -o StrictHostKeyChecking=accept-new $target "systemctl --user restart asteroid-launcher.service && sleep 3 && systemctl --user --no-pager --full status asteroid-launcher.service | sed -n '1,80p'"
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
