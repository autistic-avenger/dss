[CmdletBinding()]
param(
    [string]$BaseUrl = '__DS_LAB_PAGES_BASE_URL__',
    [string]$Destination = $(
        if ([string]::IsNullOrWhiteSpace($env:DS_LAB_PROGRAMS_DESTINATION)) {
            Join-Path -Path (Get-Location).Path -ChildPath 'ds-lab-programs'
        }
        else {
            $env:DS_LAB_PROGRAMS_DESTINATION
        }
    ),
    [switch]$Force
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

$fileNames = @(
    'Prog1.c', 'Prog2.c', 'Prog3.c', 'Prog4.c', 'Prog5.c',
    'Prog6.c', 'Prog7.c', 'Prog8.c', 'Prog9.c', 'Prog10.c'
)

$downloaded = @()
$failed = @()
$overwriteApproved = [bool]$Force

function Write-DownloadSummary {
    param(
        [string[]]$DownloadedFiles,
        [string[]]$FailedFiles
    )

    Write-Host ''
    Write-Host ('Summary: {0} downloaded, {1} failed.' -f $DownloadedFiles.Count, $FailedFiles.Count)
    foreach ($failure in $FailedFiles) {
        Write-Host ('  FAILED: {0}' -f $failure)
    }
}

try {
    $unconfiguredBaseUrl = '__DS_LAB_' + 'PAGES_BASE_URL__'
    if ($BaseUrl -eq $unconfiguredBaseUrl) {
        throw 'The Pages base URL was not configured in the published installer.'
    }

    $baseUri = [Uri]($BaseUrl.TrimEnd('/') + '/')
    $isLocalHttpTest = $baseUri.Scheme -eq 'http' -and $baseUri.IsLoopback
    if ($baseUri.Scheme -ne 'https' -and -not $isLocalHttpTest) {
        throw 'The download base URL must use HTTPS.'
    }
    if ($baseUri.Query -or $baseUri.Fragment) {
        throw 'The download base URL cannot contain a query string or fragment.'
    }

    $destinationPath = [IO.Path]::GetFullPath($Destination)
    if (-not (Test-Path -LiteralPath $destinationPath -PathType Container)) {
        New-Item -ItemType Directory -Path $destinationPath -Force | Out-Null
    }

    $existingFiles = @()
    foreach ($fileName in $fileNames) {
        $targetPath = Join-Path -Path $destinationPath -ChildPath $fileName
        if (Test-Path -LiteralPath $targetPath) {
            if (-not (Test-Path -LiteralPath $targetPath -PathType Leaf)) {
                throw ("The target path exists and is not a file: {0}" -f $targetPath)
            }
            $existingFiles += $fileName
        }
    }

    if ($existingFiles.Count -gt 0 -and -not $Force) {
        Write-Host ('Existing files found: {0}' -f ($existingFiles -join ', '))
        $answer = Read-Host 'Overwrite existing files after downloading and validating them? [y/N]'
        if ($answer -notmatch '^(?i:y|yes)$') {
            $failed += 'Cancelled because existing files were not approved for overwrite.'
            $global:LASTEXITCODE = 1
            throw 'Download cancelled; no files were changed.'
        }
        $overwriteApproved = $true
    }

    foreach ($fileName in $fileNames) {
        $targetPath = Join-Path -Path $destinationPath -ChildPath $fileName
        $temporaryName = '.{0}.{1}.{2}.download' -f $fileName, $PID, ([Guid]::NewGuid().ToString('N'))
        $temporaryPath = Join-Path -Path $destinationPath -ChildPath $temporaryName
        $fileUri = [Uri]::new($baseUri, $fileName)

        Write-Host ('Downloading {0}...' -f $fileName)
        try {
            $response = Invoke-WebRequest `
                -Uri $fileUri.AbsoluteUri `
                -OutFile $temporaryPath `
                -UseBasicParsing `
                -TimeoutSec 30 `
                -PassThru `
                -ErrorAction Stop

            $statusCode = [int]$response.StatusCode
            if ($statusCode -lt 200 -or $statusCode -ge 300) {
                throw ('The server returned HTTP {0}.' -f $statusCode)
            }
            if (-not (Test-Path -LiteralPath $temporaryPath -PathType Leaf)) {
                throw 'The request completed without creating a download file.'
            }

            $fileInfo = Get-Item -LiteralPath $temporaryPath
            if ($fileInfo.Length -eq 0) {
                throw 'The server returned an empty file.'
            }

            $contentType = ''
            if ($response.Headers) {
                $contentType = [string]$response.Headers['Content-Type']
            }
            $sourceText = [IO.File]::ReadAllText($temporaryPath)
            if ([string]::IsNullOrWhiteSpace($sourceText)) {
                throw 'The server returned a file with no readable source text.'
            }
            if ($contentType -match '(?i)text/html' -or $sourceText.TrimStart() -match '(?is)^<(?:!doctype\s+html|html\b|head\b|body\b)') {
                throw 'The server returned an HTML page instead of C source.'
            }
            if ($sourceText -notmatch '(?m)\bmain\s*\(') {
                throw 'The downloaded text does not appear to contain a C main() function.'
            }

            if (Test-Path -LiteralPath $targetPath) {
                if (-not $overwriteApproved) {
                    throw 'The destination appeared during download; refusing to overwrite it.'
                }
                Move-Item -LiteralPath $temporaryPath -Destination $targetPath -Force -ErrorAction Stop
            }
            else {
                [IO.File]::Move($temporaryPath, $targetPath)
            }

            $downloaded += $fileName
            Write-Host ('Downloaded {0}' -f $fileName)
        }
        catch {
            if (Test-Path -LiteralPath $temporaryPath) {
                Remove-Item -LiteralPath $temporaryPath -Force -ErrorAction SilentlyContinue
            }
            $failure = '{0}: {1}' -f $fileName, $_.Exception.Message
            $failed += $failure
            Write-Host ('FAILED {0}: {1}' -f $fileName, $_.Exception.Message)
        }
    }
}
catch {
    if ($failed.Count -eq 0) {
        $failed += $_.Exception.Message
    }
}

Write-DownloadSummary -DownloadedFiles $downloaded -FailedFiles $failed
if ($failed.Count -gt 0) {
    $global:LASTEXITCODE = 1
    throw ('{0} download operation(s) failed.' -f $failed.Count)
}
