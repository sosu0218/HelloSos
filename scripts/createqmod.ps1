# HelloSos — createqmod.ps1
# `qpm s qmod` から呼ばれる。ビルドして、mod.json と libhellosos.so を
# zip にまとめて HelloSos.qmod を作る (.qmod は中身が zip のファイル)。
# 未確認: QPM v1 テンプレート本来の createqmod.ps1 は `qpm qmod manifest` 等を
#   組み合わせるが、ここでは「mod.json は既にあるものを使う」一番単純な形にした。
#   最初のクラウドビルドで形が合わなければ、ログを持ち帰って直すこと。
$ErrorActionPreference = "Stop"

& pwsh ./scripts/build.ps1
if ($LASTEXITCODE -ne 0) { throw "ビルドに失敗しました。" }

$so = "./build/libhellosos.so"
if (-not (Test-Path $so)) { throw "$so がありません。" }
if (-not (Test-Path "./mod.json")) { throw "mod.json がありません。" }

$qmod = "./HelloSos.qmod"
if (Test-Path $qmod) { Remove-Item $qmod -Force }

# .qmod は zip。ルートに mod.json と libhellosos.so を入れる。
Add-Type -AssemblyName System.IO.Compression.FileSystem
if ($env:TMPDIR) {
    $tmp = Join-Path $env:TMPDIR "hellosos-qmod"
} else {
    $tmp = Join-Path ([System.IO.Path]::GetTempPath()) "hellosos-qmod"
}
if (Test-Path $tmp) { Remove-Item $tmp -Recurse -Force }
New-Item -ItemType Directory -Path $tmp | Out-Null
Copy-Item "./mod.json" (Join-Path $tmp "mod.json")
Copy-Item $so (Join-Path $tmp "libhellosos.so")
[System.IO.Compression.ZipFile]::CreateFromDirectory(
    (Resolve-Path $tmp).Path,
    (Join-Path (Resolve-Path ".").Path "HelloSos.qmod"))
Remove-Item $tmp -Recurse -Force

Write-Host "HelloSos.qmod ができました。"
