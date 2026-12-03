# Receptor de Auto Deafen para la app de Discord en Windows.
# Escucha tu canal de ntfy.sh y pulsa Ctrl+Shift+<tecla> cuando el juego lo pide.
$ErrorActionPreference = 'Stop'
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12

Add-Type -Namespace Gd -Name Keys -MemberDefinition '[DllImport("user32.dll")] public static extern void keybd_event(byte vk, byte scan, uint flags, System.UIntPtr extra);'

$file = Join-Path $PSScriptRoot 'codigo.txt'
$code = if (Test-Path $file) { (Get-Content $file -Raw).Trim() } else { '' }
while ($code -cnotmatch '^[a-z0-9]{16}$') {
    $code = (Read-Host 'Escribe el codigo que sale en el juego').Trim().ToLower()
}
Set-Content $file $code

function Press([string]$key) {
    # Solo letras, numeros y F1-F12, siempre con Ctrl+Shift
    if ($key -cmatch '^[A-Z0-9]$') { $vk = [byte][char]$key }
    elseif ($key -cmatch '^F([1-9]|1[0-2])$') { $vk = [byte](0x6F + [int]$key.Substring(1)) }
    else { return }
    $keys = [byte[]](0x11, 0x10, $vk)
    foreach ($k in $keys) { [Gd.Keys]::keybd_event($k, 0, 0, [UIntPtr]::Zero) }
    Start-Sleep -Milliseconds 60
    [array]::Reverse($keys)
    foreach ($k in $keys) { [Gd.Keys]::keybd_event($k, 0, 2, [UIntPtr]::Zero) }
}

$deafened = $false
$last = [long]0
while ($true) {
    try {
        $request = [Net.WebRequest]::Create("https://ntfy.sh/gdad-$code/json")
        $request.Timeout = 30000
        $stream = $request.GetResponse().GetResponseStream()
        $stream.ReadTimeout = 120000
        $reader = New-Object IO.StreamReader($stream)
        Write-Host 'Conectado. Deja esta ventana abierta mientras juegas.'
        while ($null -ne ($line = $reader.ReadLine())) {
            $event = $line | ConvertFrom-Json
            if ($event.event -ne 'message') { continue }
            $command, $stamp, $key = ([string]$event.message).Split(':')
            if ($command -ne 'appdeafen' -and $command -ne 'appundeafen') { continue }
            if ([long]$stamp -lt $last) { continue }
            $last = [long]$stamp
            $want = $command -eq 'appdeafen'
            if ($want -eq $deafened) { continue }
            Press $key
            $deafened = $want
            Write-Host "$command Ctrl+Shift+$key"
        }
    } catch {
        Write-Host "Sin conexion, reintentando: $($_.Exception.Message)"
    }
    Start-Sleep -Seconds 5
}
