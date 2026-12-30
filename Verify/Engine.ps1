param([Parameter(Mandatory=$true)][string]$EngineRoot)

$ErrorActionPreference='Stop'

$base=Split-Path $PSScriptRoot

$env:TEMP=$env:TMP="$base\Evidence"

[Environment]::SetEnvironmentVariable('UE-LocalDataCachePath',"$base\Evidence\DDC",'Process')

foreach($name in 'FrostCircuitStarter','FrostCircuit'){

 $dir=if($name.EndsWith('Starter')){'Starter'}else{'Reference'}

 $project="$base\$dir\$name\$name.uproject"

 & "$EngineRoot\Engine\Build\BatchFiles\Build.bat" ($name+'Editor') Win64 Development "-Project=$project" -WaitMutex -NoHotReloadFromIDE

 if($LASTEXITCODE){throw "Editor target failed"}

}

& "$EngineRoot\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun "-project=$project" -noP4 -platform=Win64 -clientconfig=Development -build -cook -map=/Engine/Maps/Entry -stage -pak -archive "-archivedirectory=$base\Evidence\Windows" -unattended

if($LASTEXITCODE){throw "UAT failed"}