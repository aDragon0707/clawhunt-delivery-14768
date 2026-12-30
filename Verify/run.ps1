$ErrorActionPreference='Stop'
$homeDir=Split-Path $PSScriptRoot
$src="$homeDir\Reference\FrostCircuit\Source\FrostCircuit"
$proof="$homeDir\Evidence"
$env:TMP=$env:TEMP=$proof
Push-Location $proof
try {
  & g++ -std=c++17 -Wall -Wextra -pedantic -I $src "$PSScriptRoot\check.cpp" -o checks.exe
  if($LASTEXITCODE){throw "test build failed"}
  & .\checks.exe | Tee-Object checks.txt
  if($LASTEXITCODE){throw "failed checks"}
  & g++ -std=c++17 -Wall -Wextra -I $src "$PSScriptRoot\Arcade.cpp" -lgdi32 -luser32 -static -mwindows -o Play.exe
  if($LASTEXITCODE){throw "preview build failed"}
  $job=Start-Process -FilePath "$proof\Play.exe" -ArgumentList '--proof' -WorkingDirectory $proof -WindowStyle Hidden -Wait -PassThru
  if($job.ExitCode){throw "preview failed"}
  foreach($img in 'intro','run'){
    & ffmpeg -v error -threads 1 -y -i "$img.bmp" -pix_fmt rgb24 -threads 1 "$img.png"
    if($LASTEXITCODE){throw "image export failed"}
  }
} finally {Pop-Location}