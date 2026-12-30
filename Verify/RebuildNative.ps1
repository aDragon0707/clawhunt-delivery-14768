param([Parameter(Mandatory=$true)][string]$EngineRoot)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$engine = (Resolve-Path -LiteralPath $EngineRoot).Path
$output = Join-Path $root 'LocalBuild'
New-Item -ItemType Directory -Path $output -Force | Out-Null
$temp = Join-Path $output 'Temp'
$ddc = Join-Path $output 'DDC'
New-Item -ItemType Directory -Path $temp,$ddc -Force | Out-Null
$env:TEMP=$temp; $env:TMP=$temp
[Environment]::SetEnvironmentVariable('UE-LocalDataCachePath',$ddc,'Process')
$build = Join-Path $engine 'Engine\Build\BatchFiles\Build.bat'
$uat = Join-Path $engine 'Engine\Build\BatchFiles\RunUAT.bat'
foreach($n in @('FrostCircuitStarter','FrostCircuit')) {
  $kind = if($n.EndsWith('Starter')) {'Starter'} else {'Reference'}
  $project = Join-Path $root "$kind\$n\$n.uproject"
  & $build ($n+'Editor') Win64 Development "-Project=$project" -WaitMutex -NoHotReloadFromIDE -MaxParallelActions=1
  if($LASTEXITCODE) {throw "Editor build failed: $n"}
}
$project = Join-Path $root 'Reference\FrostCircuit\FrostCircuit.uproject'
$archive = Join-Path $output 'Archive'
$profile = Join-Path $output 'CookProfile'
$cooker = "-SkipZenStore -DisablePlugins=AndroidFileServer -DDC=(InstalledEnginePak,Local) -LocalDataCachePath=$ddc -UserDir=$profile -NoShaderWorker -NoSound -NoSplash -CookProcessCount=1 -corelimit=2"
& $uat BuildCookRun "-project=$project" -installed -noP4 -platform=Win64 -clientconfig=Development -build -cook -map=/Engine/Maps/Entry -stage -pak -archive "-archivedirectory=$archive" -unattended -NoZenAutoLaunch "-ubtargs=-MaxParallelActions=1 -NoUBA -NoXGE -NoFASTBuild -NoSNDBS" "-AdditionalCookerOptions=$cooker"
if($LASTEXITCODE) {throw "Windows build failed"}
Write-Host "Rebuilt locally. Open $archive\Windows\FrostCircuit.exe"
