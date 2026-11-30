param([string]$ProjectRoot = $PSScriptRoot)

$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing

$directory = Join-Path $ProjectRoot 'resource/font'
$null = New-Item -ItemType Directory -Force $directory
$codes = @(0x20..0x7e) + @(0xac00..0xd7a3) + @(0x3131..0x318e)
$atlasSize = 2048
$format = [Drawing.StringFormat]::GenericTypographic.Clone()
$format.Alignment = [Drawing.StringAlignment]::Center
$format.LineAlignment = [Drawing.StringAlignment]::Center
$format.FormatFlags = [Drawing.StringFormatFlags]::NoWrap -bor [Drawing.StringFormatFlags]::NoClip

try {
    foreach ($size in 16, 21, 44) {
        $cell = $size + 8
        $columns = [int][Math]::Floor($atlasSize / $cell)
        $perPage = $columns * $columns
        $font = [Drawing.Font]::new('Malgun Gothic', $size, [Drawing.FontStyle]::Bold, [Drawing.GraphicsUnit]::Pixel)
        try {
            if ($font.Name -ne 'Malgun Gothic' -and $font.Name -ne '맑은 고딕') {
                throw 'Install Malgun Gothic before generating the atlases.'
            }
            for ($start = 0; $start -lt $codes.Count; $start += $perPage) {
                $bitmap = [Drawing.Bitmap]::new($atlasSize, $atlasSize, [Drawing.Imaging.PixelFormat]::Format32bppArgb)
                $graphics = [Drawing.Graphics]::FromImage($bitmap)
                try {
                    $graphics.Clear([Drawing.Color]::Transparent)
                    $graphics.TextRenderingHint = [Drawing.Text.TextRenderingHint]::AntiAliasGridFit
                    for ($slot = 0; $slot -lt [Math]::Min($perPage, $codes.Count - $start); $slot++) {
                        $x = ($slot % $columns) * $cell
                        $y = [Math]::Floor($slot / $columns) * $cell
                        $box = [Drawing.RectangleF]::new($x, $y, $cell, $cell)
                        $graphics.DrawString([string][char]$codes[$start + $slot], $font, [Drawing.Brushes]::White, $box, $format)
                    }
                } finally {
                    $graphics.Dispose()
                }
                try {
                    $page = [int]($start / $perPage)
                    $bitmap.Save((Join-Path $directory "malgun-$size-$page.png"), [Drawing.Imaging.ImageFormat]::Png)
                } finally {
                    $bitmap.Dispose()
                }
            }
        } finally {
            $font.Dispose()
        }
    }
} finally {
    $format.Dispose()
}