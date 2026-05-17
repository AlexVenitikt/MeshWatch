param(
    [string]$User = "ceres",
    [string]$DeviceHost = "192.168.2.109",
    [string]$RemoteDir = "/home/ceres/meshwatch",
    [string]$RemoteBinaryName = "meshwatch-watch-app",
    [string]$RemoteLog = "/home/ceres/meshwatch/meshwatch-watch-app.log",
    [string]$UnitName = "meshwatch-watch-app"
)

$target = "$User@$DeviceHost"
$remoteBinary = "$RemoteDir/$RemoteBinaryName"
$remoteLauncher = "$RemoteDir/run-meshwatch.sh"
$remoteCommand = "killall '$RemoteBinaryName' >/dev/null 2>&1 || true; rm -f '$RemoteLog'; env XDG_RUNTIME_DIR=/run/user/1000 WAYLAND_DISPLAY=wayland-0 invoker --type=generic --single-instance --no-wait --desktop-file=/home/ceres/.local/share/applications/meshwatch.desktop '$remoteLauncher' > '$RemoteLog' 2>&1; sleep 3; echo --- pid ---; pidof '$RemoteBinaryName' || pgrep -af '$RemoteBinaryName|run-meshwatch' || true; echo --- log ---; tail -n 80 '$RemoteLog' || true"

ssh -n -o StrictHostKeyChecking=accept-new $target $remoteCommand
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
