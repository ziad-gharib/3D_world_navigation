<#
.SYNOPSIS
    Validates Scene 2 (and cross-scene) Wavefront .obj / .mtl 3D assets for WorldNav3D.
.DESCRIPTION
    Checks:
      1. Model count in assets/models/scene2 (>= 8 unique .obj models required).
      2. Zero duplicates across scene1, scene2, and player (by filename and SHA-256 hash).
      3. OBJ geometry health: vertices (v), UVs (vt), normals (vn), faces (f), mtllib.
      4. 3D bounding box (W x H x D), pivot Y check, suggested scale to ~1.8m, and targetOffset.
      5. MTL material hygiene: verifies map_Kd diffuse texture exists and uses relative paths.
         Use -FixPaths to automatically rewrite broken absolute map_Kd paths to relative paths
         when the matching texture file is found inside the model directory.
.EXAMPLE
    .\tools\validate_scene2_assets.ps1
    .\tools\validate_scene2_assets.ps1 -FixPaths
#>

param(
    [string]$AssetsRoot = (Join-Path $PSScriptRoot "..\assets\models"),
    [switch]$FixPaths,
    [double]$DefaultTargetHeightMeters = 1.8
)

$ErrorActionPreference = "Stop"

function Write-Pass($msg) { Write-Host "  [PASS] $msg" -ForegroundColor Green }
function Write-Warn($msg) { Write-Host "  [WARN] $msg" -ForegroundColor Yellow }
function Write-Fail($msg) { Write-Host "  [FAIL] $msg" -ForegroundColor Red }
function Write-Info($msg) { Write-Host "  [INFO] $msg" -ForegroundColor Cyan }

if (-not (Test-Path $AssetsRoot)) {
    Write-Fail "Assets root not found: $AssetsRoot"
    exit 1
}

$AssetsRoot = (Resolve-Path $AssetsRoot).Path
$scene1Dir = Join-Path $AssetsRoot "scene1"
$scene2Dir = Join-Path $AssetsRoot "scene2"
$playerDir = Join-Path $AssetsRoot "player"

Write-Host "============================================================" -ForegroundColor White
Write-Host " WorldNav3D -- Stage 2 Asset Hygiene & Zero-Duplicate Audit" -ForegroundColor White
Write-Host "============================================================" -ForegroundColor White
Write-Host "Assets root: $AssetsRoot"
if ($FixPaths) {
    Write-Info "-FixPaths enabled: absolute map_Kd paths will be rewritten to relative paths when texture is found locally."
}
Write-Host ""

$errors = 0
$warnings = 0

# Collect all .obj files across player, scene1, scene2
$allObjFiles = @()
foreach ($scope in @(
    @{ Name = "player"; Path = $playerDir },
    @{ Name = "scene1"; Path = $scene1Dir },
    @{ Name = "scene2"; Path = $scene2Dir }
)) {
    if (Test-Path $scope.Path) {
        $found = Get-ChildItem -Path $scope.Path -Filter "*.obj" -Recurse -File
        foreach ($f in $found) {
            $hash = (Get-FileHash -Path $f.FullName -Algorithm SHA256).Hash
            $allObjFiles += [PSCustomObject]@{
                Scope    = $scope.Name
                File     = $f
                FileName = $f.Name.ToLowerInvariant()
                Hash     = $hash
            }
        }
    }
}

$scene2Objs = @($allObjFiles | Where-Object { $_.Scope -eq "scene2" })

# ----------------------------------------------------------------------------
# 1. Model Count Check
# ----------------------------------------------------------------------------
Write-Host "[1/3] Model Count Check (Scene 2)" -ForegroundColor White
if ($scene2Objs.Count -eq 0) {
    Write-Warn "No .obj files found under $scene2Dir yet. Drop downloaded .obj/.mtl/texture folders into assets/models/scene2/<model_name>/ and re-run."
    $warnings++
} elseif ($scene2Objs.Count -lt 8) {
    Write-Fail "Found $($scene2Objs.Count) .obj model(s) in Scene 2; minimum required is 8 unique models."
    $errors++
} else {
    Write-Pass "Found $($scene2Objs.Count) .obj models in Scene 2 (>= 8 required)."
}
Write-Host ""

# ----------------------------------------------------------------------------
# 2. Cross-Scene Zero-Duplicate Check (Filename & Content Hash)
# ----------------------------------------------------------------------------
Write-Host "[2/3] Zero-Duplicate Audit (player + scene1 + scene2)" -ForegroundColor White
$dupFound = $false

$byHash = $allObjFiles | Group-Object -Property Hash | Where-Object { $_.Count -gt 1 }
foreach ($grp in $byHash) {
    $dupFound = $true
    $errors++
    $paths = ($grp.Group | ForEach-Object { "$($_.Scope): $($_.File.FullName)" }) -join " | "
    Write-Fail "Identical file content (SHA-256 duplicate): $paths"
}

$byName = $allObjFiles | Group-Object -Property FileName | Where-Object { $_.Count -gt 1 }
foreach ($grp in $byName) {
    $dupFound = $true
    $warnings++
    $paths = ($grp.Group | ForEach-Object { "$($_.Scope): $($_.File.FullName)" }) -join " | "
    Write-Warn "Same .obj filename used in multiple places (verify they are distinct models): $paths"
}

if (-not $dupFound) {
    Write-Pass "No duplicate .obj files detected across player, scene1, and scene2."
}
Write-Host ""

# ----------------------------------------------------------------------------
# 3. Per-Model OBJ Geometry, Bounds & MTL Texture Validation (Scene 2)
# ----------------------------------------------------------------------------
Write-Host "[3/3] Scene 2 OBJ & MTL Inspection" -ForegroundColor White

foreach ($entry in $scene2Objs) {
    $objFile = $entry.File
    $objDir = $objFile.DirectoryName
    Write-Host "------------------------------------------------------------"
    Write-Host "Model: $($objFile.Name)  ($($objFile.FullName))" -ForegroundColor Cyan

    $vCount = 0
    $vtCount = 0
    $vnCount = 0
    $fCount = 0
    $mtllibs = New-Object System.Collections.Generic.List[string]

    $minX = [double]::PositiveInfinity; $maxX = [double]::NegativeInfinity
    $minY = [double]::PositiveInfinity; $maxY = [double]::NegativeInfinity
    $minZ = [double]::PositiveInfinity; $maxZ = [double]::NegativeInfinity

    $reader = [System.IO.StreamReader]::new($objFile.FullName)
    try {
        while (($line = $reader.ReadLine()) -ne $null) {
            $trimmed = $line.Trim()
            if ($trimmed.Length -lt 2 -or $trimmed.StartsWith("#")) { continue }

            if ($trimmed.StartsWith("v ")) {
                $parts = $trimmed -split "\s+"
                if ($parts.Length -ge 4) {
                    $x = [double]::Parse($parts[1], [System.Globalization.CultureInfo]::InvariantCulture)
                    $y = [double]::Parse($parts[2], [System.Globalization.CultureInfo]::InvariantCulture)
                    $z = [double]::Parse($parts[3], [System.Globalization.CultureInfo]::InvariantCulture)
                    if ($x -lt $minX) { $minX = $x }; if ($x -gt $maxX) { $maxX = $x }
                    if ($y -lt $minY) { $minY = $y }; if ($y -gt $maxY) { $maxY = $y }
                    if ($z -lt $minZ) { $minZ = $z }; if ($z -gt $maxZ) { $maxZ = $z }
                    $vCount++
                }
            } elseif ($trimmed.StartsWith("vt ")) {
                $vtCount++
            } elseif ($trimmed.StartsWith("vn ")) {
                $vnCount++
            } elseif ($trimmed.StartsWith("f ")) {
                $fCount++
            } elseif ($trimmed.StartsWith("mtllib ")) {
                $mtlName = $trimmed.Substring(7).Trim()
                if (-not [string]::IsNullOrWhiteSpace($mtlName) -and -not $mtllibs.Contains($mtlName)) {
                    $mtllibs.Add($mtlName)
                }
            }
        }
    } finally {
        $reader.Close()
    }

    Write-Info ("Geometry: v={0}, vt={1}, vn={2}, faces={3}" -f $vCount, $vtCount, $vnCount, $fCount)

    if ($vCount -eq 0 -or $fCount -eq 0) {
        Write-Fail "Empty geometry (no vertices or faces)."
        $errors++
    }
    if ($vtCount -eq 0) {
        Write-Fail "Missing texture coordinates (vt=0)! Model will NOT display textures cleanly."
        $errors++
    } else {
        Write-Pass "UV texture coordinates present (vt=$vtCount)."
    }
    if ($vnCount -eq 0) {
        Write-Warn "Missing vertex normals (vn=0). Ensure Member 1's loader computes normals or re-export with normals."
        $warnings++
    }

    if ($vCount -gt 0) {
        $sizeX = $maxX - $minX
        $sizeY = $maxY - $minY
        $sizeZ = $maxZ - $minZ
        $maxDim = [Math]::Max($sizeX, [Math]::Max($sizeY, $sizeZ))
        Write-Info ("Bounds: W={0:N3}, H={1:N3}, D={2:N3} | Y=[{3:N3}, {4:N3}]" -f $sizeX, $sizeY, $sizeZ, $minY, $maxY)

        if ($sizeY -gt 0.0001) {
            $suggestedScale = $DefaultTargetHeightMeters / $sizeY
            $centerYAfterScale = (($minY + $maxY) * 0.5) * $suggestedScale
            $groundOffsetY = -$minY * $suggestedScale
            Write-Info ("Scale hint for ~{0:N1}m tall: baseTransform.scale = {{{1:N4}f}} | floor Y offset = {2:N3}f | interactable targetOffset.y ~= {3:N3}f" -f `
                $DefaultTargetHeightMeters, $suggestedScale, $groundOffsetY, ($centerYAfterScale + $groundOffsetY))
        }
        if ($maxDim -gt 50.0 -or $maxDim -lt 0.05) {
            Write-Warn ("Unusual raw mesh scale (max dimension = {0:N3}). Remember to normalize via baseTransform.scale." -f $maxDim)
            $warnings++
        }
    }

    # Validate MTL files and map_Kd diffuse textures
    if ($mtllibs.Count -eq 0) {
        Write-Fail "No 'mtllib' referenced in OBJ — model has no material/texture definition!"
        $errors++
        continue
    }

    $diffuseTexturesFound = 0
    foreach ($mtlRel in $mtllibs) {
        $mtlPath = Join-Path $objDir $mtlRel
        if (-not (Test-Path $mtlPath)) {
            Write-Fail "Referenced MTL file missing: $mtlPath"
            $errors++
            continue
        }

        $mtlLines = Get-Content -Path $mtlPath
        $mtlModified = $false
        $newMtlLines = New-Object System.Collections.Generic.List[string]
        $currentMat = "(default)"
        $matHasMapKd = @{}

        foreach ($mLine in $mtlLines) {
            $mTrim = $mLine.Trim()
            if ($mTrim -match "^newmtl\s+(.+)$") {
                $currentMat = $Matches[1].Trim()
                if (-not $matHasMapKd.ContainsKey($currentMat)) {
                    $matHasMapKd[$currentMat] = $false
                }
                $newMtlLines.Add($mLine)
                continue
            }

            if ($mTrim -match "^map_Kd\s+(.+)$") {
                $texSpec = $Matches[1].Trim()
                # Strip optional MTL texture flags like -s / -o / -bm if present; take final path token if no spaces
                $texPathToken = $texSpec
                $isAbsolute = [System.IO.Path]::IsPathRooted($texPathToken) -or ($texPathToken -match "^[A-Za-z]:[/\\]")

                $resolvedTex = $null
                if (-not $isAbsolute) {
                    $candidate = Join-Path $objDir $texPathToken
                    if (Test-Path $candidate) { $resolvedTex = $candidate }
                }

                if ($isAbsolute) {
                    $texLeaf = [System.IO.Path]::GetFileName($texPathToken)
                    $localMatch = Get-ChildItem -Path $objDir -Filter $texLeaf -Recurse -File -ErrorAction SilentlyContinue | Select-Object -First 1
                    if ($FixPaths -and $localMatch) {
                        $relFixed = $localMatch.FullName.Substring($objDir.Length).TrimStart('\', '/').Replace('\', '/')
                        $newMtlLines.Add("map_Kd $relFixed")
                        $mtlModified = $true
                        $resolvedTex = $localMatch.FullName
                        Write-Pass "Fixed absolute map_Kd in $($mtlRel) [$currentMat] -> $relFixed"
                    } else {
                        Write-Fail "Absolute texture path in $($mtlRel) [$currentMat]: '$texPathToken' (re-run with -FixPaths or make relative)."
                        $errors++
                        $newMtlLines.Add($mLine)
                    }
                } else {
                    $newMtlLines.Add($mLine)
                    if (-not $resolvedTex) {
                        Write-Fail "Missing diffuse texture in $($mtlRel) [$currentMat]: '$texPathToken' (not found under $objDir)."
                        $errors++
                    } else {
                        $sizeKB = [Math]::Round((Get-Item $resolvedTex).Length / 1024.0, 1)
                        Write-Pass "Diffuse texture OK [$currentMat]: $texPathToken (${sizeKB} KB)"
                    }
                }

                if ($resolvedTex) {
                    $matHasMapKd[$currentMat] = $true
                    $diffuseTexturesFound++
                }
                continue
            }

            $newMtlLines.Add($mLine)
        }

        if ($mtlModified) {
            Set-Content -Path $mtlPath -Value $newMtlLines -Encoding ASCII
        }

        foreach ($matName in $matHasMapKd.Keys) {
            if (-not $matHasMapKd[$matName]) {
                Write-Warn "Material '$matName' in $mtlRel has no map_Kd diffuse texture (flat color material may lose rubric points)."
                $warnings++
            }
        }
    }

    if ($diffuseTexturesFound -eq 0) {
        Write-Fail "No valid map_Kd diffuse texture found for $($objFile.Name)!"
        $errors++
    }
}

Write-Host ""
Write-Host "============================================================" -ForegroundColor White
Write-Host (" Audit Summary: {0} Scene 2 model(s) | {1} error(s) | {2} warning(s)" -f $scene2Objs.Count, $errors, $warnings) -ForegroundColor White
Write-Host "============================================================" -ForegroundColor White

if ($errors -gt 0) {
    exit 1
}
exit 0
