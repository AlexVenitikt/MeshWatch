param(
    [string]$User = "ceres",
    [string]$DeviceHost = "192.168.2.109",
    [string]$RemoteBinary = "/home/ceres/meshwatch/meshwatch-watch-app",
    [string]$RemoteLauncher = "/home/ceres/meshwatch/run-meshwatch.sh",
    [string]$DesktopFile = "/home/ceres/.local/share/applications/meshwatch.desktop",
    [string]$Icon = "ios-chatboxes-outline"
)

$target = "$User@$DeviceHost"
$launcherContent = @"
#!/bin/sh
export XDG_RUNTIME_DIR=/run/user/1000
export WAYLAND_DISPLAY=wayland-0
export QT_QPA_PLATFORM=wayland
exec $RemoteBinary
"@

$desktopContent = @"
[Desktop Entry]
Type=Application
Categories=Applications;
Exec=$RemoteLauncher
Icon=$Icon
X-Asteroid-Center-Color=#3AA6FF
X-Asteroid-Outer-Color=#07131C
Name=MeshWatch
"@

$escapedLauncher = $launcherContent -replace "`r",""
$escapedDesktop = $desktopContent -replace "`r",""
$remoteCommand = @"
mkdir -p /home/ceres/meshwatch &&
mkdir -p /home/ceres/.local/share/applications &&
cat > '$RemoteLauncher' <<'EOF'
$escapedLauncher
EOF
chmod 0755 '$RemoteLauncher' &&
cat > '$DesktopFile' <<'EOF'
$escapedDesktop
EOF
chmod 0644 '$DesktopFile' &&
echo '--- launcher ---' &&
sed -n '1,20p' '$RemoteLauncher' &&
echo '--- desktop ---' &&
sed -n '1,40p' '$DesktopFile'
"@

ssh -n -o StrictHostKeyChecking=accept-new $target $remoteCommand
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
