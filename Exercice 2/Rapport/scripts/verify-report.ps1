Add-Type -AssemblyName System.Drawing
$reportRoot = Split-Path $PSScriptRoot -Parent
$previewFolder = Join-Path ([System.IO.Path]::GetTempPath()) ('rapport-hd-check-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $previewFolder | Out-Null
& pdftoppm -png -scale-to 1000 (Join-Path $reportRoot 'GRAN_YASSINE_RAPPORT2.pdf') (Join-Path $previewFolder 'page')
if ($LASTEXITCODE -ne 0) { throw 'PDF rendering failed' }
$pages = @(Get-ChildItem -LiteralPath $previewFolder -Filter 'page-*.png' | Sort-Object Name)
for ($start=0; $start -lt $pages.Count; $start+=12) {
    $sheet = New-Object System.Drawing.Bitmap 1400,1560
    $graphics = [System.Drawing.Graphics]::FromImage($sheet)
    $graphics.Clear([System.Drawing.Color]::LightGray)
    $font = New-Object System.Drawing.Font 'Arial',11
    for ($i=0; $i -lt 12 -and ($start+$i) -lt $pages.Count; $i++) {
        $img = [System.Drawing.Image]::FromFile($pages[$start+$i].FullName)
        $x=($i % 4)*350; $y=[math]::Floor($i/4)*520
        $graphics.DrawImage($img,[int]$x,[int]($y+22),350,495)
        $graphics.DrawString(('PDF page ' + ($start+$i+1)),$font,[System.Drawing.Brushes]::Black,$x,$y)
        $img.Dispose()
    }
    $sheet.Save((Join-Path $previewFolder ('sheet-'+($start+1)+'.png')),[System.Drawing.Imaging.ImageFormat]::Png)
    $font.Dispose();$graphics.Dispose();$sheet.Dispose()
}
Write-Output $previewFolder
