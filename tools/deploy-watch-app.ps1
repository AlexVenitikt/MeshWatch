param(
    [string]$User = "ceres",
    [string]$DeviceHost = "192.168.2.109",
    [string]$LocalBinary = "apps/watch-app/build/meshwatch-watch-app",
    [string]$RemoteDir = "/home/ceres/meshwatch",
    [string]$RemoteBinaryName = "meshwatch-watch-app"
)

$target = "$User@$DeviceHost"
$resolvedLocalBinary = Join-Path (Get-Location) $LocalBinary
$remoteBinary = "$RemoteDir/$RemoteBinaryName"
$remoteTempBinary = "$remoteBinary.new"

if (-not (Test-Path $resolvedLocalBinary)) {
    Write-Error "Local binary not found: $resolvedLocalBinary"
    exit 1
}

ssh -n -o StrictHostKeyChecking=accept-new $target "mkdir -p '$RemoteDir' && systemctl --user stop '$RemoteBinaryName'.service >/dev/null 2>&1 || true && killall '$RemoteBinaryName' >/dev/null 2>&1 || true && rm -f '$remoteTempBinary'"
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

scp -o StrictHostKeyChecking=accept-new $resolvedLocalBinary "${target}:$remoteTempBinary"
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

ssh -n -o StrictHostKeyChecking=accept-new $target "mv '$remoteTempBinary' '$remoteBinary' && chmod +x '$remoteBinary' && ls -l '$remoteBinary' && file '$remoteBinary' && (ldd '$remoteBinary' || true)"
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
