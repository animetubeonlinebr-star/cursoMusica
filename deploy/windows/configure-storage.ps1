# CursoMusica — configura o armazenamento central no PostgreSQL (ADR 0010).
#
# O instalador roda este script depois de copiar os arquivos e de garantir o
# banco (ensure-database.ps1). Ele faz duas coisas:
#
#   1. escreve %APPDATA%\CursoMusica\CursoMusica.bootstrap com o modo
#      "postgres" e os dados de conexao. Esse arquivo e o UNICO que fica na
#      maquina: o app passa a ler e gravar contas, progresso e preferencias no
#      banco, sem usar mais o CursoMusica.settings;
#   2. quando existe um CursoMusica.settings de uma instalacao anterior, roda o
#      CursoMusicaMigrator para levar contas, gates, acertos e preferencias
#      para o banco (o migrador tambem guarda o arquivo original como bytes, e
#      `--export` devolve o arquivo identico).
#
# A senha nunca e escrita nem passada por argumento: vem do ambiente
# (PGPASSWORD) ou do pgpass do usuario, como no restante do app
# (docs/SECURITY.md).
#
# Codigos de saida: 0 ok · 1 bootstrap nao escrito · 2 migracao falhou

param(
    [string]$DbHost   = "localhost",
    [int]   $DbPort   = 5432,
    [string]$Database = "curso-musica",
    [string]$Schema   = "curso-musica",
    [string]$DbUser   = "postgres",
    [string]$InstallDir = $PSScriptRoot,
    [switch]$Migrate,
    [switch]$LocalOnly
)

$ErrorActionPreference = "Continue"

if ($env:PGHOST)                 { $DbHost   = $env:PGHOST }
if ($env:PGPORT)                 { $DbPort   = [int]$env:PGPORT }
if ($env:PGDATABASE)             { $Database = $env:PGDATABASE }
if ($env:CURSOMUSICA_PG_SCHEMA)  { $Schema   = $env:CURSOMUSICA_PG_SCHEMA }
if ($env:PGUSER)                 { $DbUser   = $env:PGUSER }

$logPath = Join-Path $env:TEMP "cursomusica-storage.log"

function Write-Log([string]$message) {
    $line = "{0} {1}" -f (Get-Date -Format "s"), $message
    Add-Content -Path $logPath -Value $line -ErrorAction SilentlyContinue
    Write-Host $line
}

$appData = Join-Path $env:APPDATA "CursoMusica"
$bootstrap = Join-Path $appData "CursoMusica.bootstrap"
$settings = Join-Path $appData "CursoMusica.settings"

New-Item -ItemType Directory -Force -Path $appData | Out-Null

$mode = if ($LocalOnly) { "local" } else { "postgres" }

$xml = @"
<?xml version="1.0" encoding="UTF-8"?>

<PROPERTIES>
  <VALUE name="storage/mode" val="$mode"/>
  <VALUE name="database/host" val="$DbHost"/>
  <VALUE name="database/port" val="$DbPort"/>
  <VALUE name="database/user" val="$DbUser"/>
  <VALUE name="database/name" val="$Database"/>
  <VALUE name="database/schema" val="$Schema"/>
</PROPERTIES>
"@

try {
    Set-Content -Path $bootstrap -Value $xml -Encoding UTF8
    Write-Log "bootstrap escrito em $bootstrap (modo $mode, $DbHost`:$DbPort/$Database schema $Schema)"
}
catch {
    Write-Log "falha ao escrever o bootstrap: $_"
    exit 1
}

if ($LocalOnly) {
    Write-Log "modo local pedido: nenhuma migracao sera feita"
    exit 0
}

if (-not $Migrate) {
    Write-Log "migracao nao pedida"
    exit 0
}

if (-not (Test-Path $settings)) {
    Write-Log "sem CursoMusica.settings anterior: nada a migrar"
    exit 0
}

$migrator = Join-Path $InstallDir "CursoMusicaMigrator.exe"

if (-not (Test-Path $migrator)) {
    Write-Log "migrador nao encontrado em $migrator"
    exit 2
}

Write-Log "migrando $settings para $DbHost`:$DbPort/$Database (schema $Schema)"
$output = & $migrator --settings $settings --host $DbHost --port "$DbPort" --user $DbUser --database $Database --schema $Schema 2>&1
$code = $LASTEXITCODE
foreach ($line in $output) { Write-Log "migrador: $line" }

if ($code -ne 0) {
    Write-Log "migracao falhou (codigo $code); o arquivo original continua intacto"
    exit 2
}

Write-Log "migracao concluida; o arquivo original foi guardado no banco (byte a byte)"
exit 0
