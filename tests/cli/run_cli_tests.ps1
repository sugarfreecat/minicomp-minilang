param(
    [string]$Executable = 'build\MiniComp.exe'
)

$ErrorActionPreference = 'Stop'
$repositoryRoot = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$executablePath = (Resolve-Path (Join-Path $repositoryRoot $Executable)).Path

$cases = @(
    @{
        Name = 'lexical error'
        Source = 'tests\cli\lexical_error.minilang'
        Input = ''
        ExitCode = 1
        OutputPattern = ''
        ErrorText = "Unexpected character '@'"
    },
    @{
        Name = 'syntax error'
        Source = 'tests\cli\syntax_error.minilang'
        Input = ''
        ExitCode = 1
        OutputPattern = ''
        ErrorText = 'Syntax error'
    },
    @{
        Name = 'runtime error'
        Source = 'tests\cli\division_by_zero.minilang'
        Input = ''
        ExitCode = 1
        OutputPattern = '=== Program output ===\r?\n7\r?\n'
        ErrorText = 'Division by zero'
    },
    @{
        Name = 'read and write'
        Source = 'tests\cli\read_input.minilang'
        Input = "5`n3`n"
        ExitCode = 0
        OutputPattern = '=== Program output ===\r?\n8\r?\n'
        ErrorText = ''
    }
)

foreach ($case in $cases) {
    $sourcePath = (Resolve-Path (Join-Path $repositoryRoot $case.Source)).Path
    $startInfo = New-Object System.Diagnostics.ProcessStartInfo
    $startInfo.FileName = $executablePath
    $startInfo.Arguments = '"' + $sourcePath + '"'
    $startInfo.WorkingDirectory = $repositoryRoot
    $startInfo.UseShellExecute = $false
    $startInfo.CreateNoWindow = $true
    $startInfo.RedirectStandardInput = $true
    $startInfo.RedirectStandardOutput = $true
    $startInfo.RedirectStandardError = $true

    $process = New-Object System.Diagnostics.Process
    $process.StartInfo = $startInfo

    try {
        if (-not $process.Start()) {
            throw "Could not start MiniComp for CLI case '$($case.Name)'"
        }

        $stdoutTask = $process.StandardOutput.ReadToEndAsync()
        $stderrTask = $process.StandardError.ReadToEndAsync()
        $process.StandardInput.Write($case.Input)
        $process.StandardInput.Close()
        $process.WaitForExit()

        $stdout = $stdoutTask.Result
        $stderr = $stderrTask.Result

        if ($process.ExitCode -ne $case.ExitCode) {
            throw "CLI case '$($case.Name)' returned $($process.ExitCode), expected $($case.ExitCode).`nstdout:`n$stdout`nstderr:`n$stderr"
        }

        if ($case.OutputPattern -and $stdout -notmatch $case.OutputPattern) {
            throw "CLI case '$($case.Name)' output did not match '$($case.OutputPattern)'.`nstdout:`n$stdout"
        }

        if ($case.ErrorText -and -not $stderr.Contains($case.ErrorText)) {
            throw "CLI case '$($case.Name)' did not report '$($case.ErrorText)'.`nstderr:`n$stderr"
        }

        if (-not $case.ErrorText -and $stderr) {
            throw "CLI case '$($case.Name)' unexpectedly wrote to stderr:`n$stderr"
        }

        Write-Output "PASS: CLI $($case.Name)"
    } catch {
        [Console]::Error.WriteLine($_.Exception.Message)
        exit 1
    } finally {
        $process.Dispose()
    }
}
