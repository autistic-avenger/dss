# Data Structures Lab Programs

## Project overview

This repository hosts ten independent C lab programs as directly downloadable files. The download installer copies their source text without editing it. Each source file remains an independent program with its own `main()` function.

## Experiments

1. `Prog1.c` — Barbell Loading System (Stack)
2. `Prog2.c` — Calculator (Infix to Postfix)
3. `Prog3.c` — Postfix Expression Evaluation
4. `Prog4.c` — Bakery Order Counter (Circular Queue)
5. `Prog5.c` — Train Coach Management (Singly Linked List)
6. `Prog6.c` — Music Playlist (Doubly Circular Linked List)
7. `Prog7.c` — Employee Directory (Binary Search Tree)
8. `Prog8.c` — Hospital Emergency Triage (Max Heap)
9. `Prog9.c` — Road Trip Explorer (Graph BFS and DFS)
10. `Prog10.c` — Library Catalog (Hash Table with Chaining)

## Individual downloads

To download one file into the current directory, use its verified GitHub raw URL with `curl.exe -fLO`:

```powershell
curl.exe -fLO https://raw.githubusercontent.com/autistic-avenger/dss/main/Prog1.c
curl.exe -fLO https://raw.githubusercontent.com/autistic-avenger/dss/main/Prog2.c
curl.exe -fLO https://raw.githubusercontent.com/autistic-avenger/dss/main/Prog3.c
curl.exe -fLO https://raw.githubusercontent.com/autistic-avenger/dss/main/Prog4.c
curl.exe -fLO https://raw.githubusercontent.com/autistic-avenger/dss/main/Prog5.c
curl.exe -fLO https://raw.githubusercontent.com/autistic-avenger/dss/main/Prog6.c
curl.exe -fLO https://raw.githubusercontent.com/autistic-avenger/dss/main/Prog7.c
curl.exe -fLO https://raw.githubusercontent.com/autistic-avenger/dss/main/Prog8.c
curl.exe -fLO https://raw.githubusercontent.com/autistic-avenger/dss/main/Prog9.c
curl.exe -fLO https://raw.githubusercontent.com/autistic-avenger/dss/main/Prog10.c
```

## Download all programs on Windows

Run this in PowerShell to create a `ds-lab-programs` folder under the current directory and download all ten files:

```powershell
irm https://raw.githubusercontent.com/autistic-avenger/dss/main/install.ps1 | iex
```

If files already exist in the destination, the installer asks before replacing them. Each download is first saved to a temporary file, checked for an HTTP error, empty content, an HTML response, and a missing `main()` function, then moved into place. Use `-Force` when running a previously downloaded local copy if you explicitly want to overwrite without a prompt.

### Download into a specific folder

Set the destination for the current PowerShell process before invoking the installer. Paths containing spaces are supported:

```powershell
$env:DS_LAB_PROGRAMS_DESTINATION = 'C:\Course Files\Data Structures'
try {
    irm https://raw.githubusercontent.com/autistic-avenger/dss/main/install.ps1 | iex
}
finally {
    Remove-Item Env:\DS_LAB_PROGRAMS_DESTINATION -ErrorAction SilentlyContinue
}
```

### Download one file

Use the matching individual `curl.exe -fLO` command above. It saves that source file in the current directory.

### Inspect the installer before running it

Download and read the script first, then execute that reviewed text without changing the machine's PowerShell execution policy:

```powershell
$installerUrl = 'https://raw.githubusercontent.com/autistic-avenger/dss/main/install.ps1'
Invoke-WebRequest -Uri $installerUrl -OutFile .\install.ps1
Get-Content -LiteralPath .\install.ps1 -Raw
$installer = Get-Content -LiteralPath .\install.ps1 -Raw
Invoke-Expression $installer
```

To choose a destination, set `$env:DS_LAB_PROGRAMS_DESTINATION` before the last line as shown above. The installer only downloads the ten listed C files; it does not run downloaded code or collect data.

## Compile and run with GCC

Compile one program at a time from the folder containing its source. On Windows, for example:

```powershell
gcc Prog1.c -o Prog1.exe
.\Prog1.exe
```

Repeat with the desired filename and executable name. On Unix-like systems, postfix evaluation may require the math library:

```bash
gcc Prog3.c -o Prog3 -lm
./Prog3
```

## Configure GitHub Pages

1. Create a public GitHub repository named `dss` under the `autistic-avenger` account and push this project to its `main` branch.
2. In **Settings → Pages**, choose **GitHub Actions** as the deployment source.
3. The workflow checks and stages only the ten C files, `install.ps1`, and this README at the site root. It deploys on each push to `main`.
4. Check the **Actions** tab and wait for “Deploy programs to GitHub Pages” to complete before sharing any download URL.

GitHub Pages currently routes this account's Pages hostname to a custom domain that returns 404 for the `dss` project path. The published files are therefore served and linked through GitHub's raw-content URLs, which have been checked for all ten programs.

## Troubleshooting

- **HTTP 404 on Pages:** This account's Pages hostname redirects to a custom domain that currently returns 404 for this project. Use the raw-content download commands above.
- **Repository visibility:** Use a public repository for free public hosting. A private repository may not provide the requested publicly downloadable files on the free plan.
- **Deployment failure:** Check the latest run under **Actions**. Confirm that all ten `Prog1.c` through `Prog10.c` files exist and are non-empty, the deployment branch is `main`, and Pages is set to **GitHub Actions**.
- **Installer reports HTML:** This usually means the requested path returned a Pages error page. Confirm deployment completed and that the installer and C sources are published at the site root.
