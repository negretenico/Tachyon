# escape=`
FROM mcr.microsoft.com/dotnet/framework/sdk:4.8-windowsservercore-ltsc2019

SHELL ["cmd", "/S", "/C"]

# Install Visual Studio Build Tools with C++23 module support and CMake
RUN curl -SL --output vs_buildtools.exe https://aka.ms/vs/17/release/vs_buildtools.exe `
    && vs_buildtools.exe --quiet --wait --norestart --nocache `
        --installPath C:\BuildTools `
        --add Microsoft.VisualStudio.Workload.VCTools `
        --add Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
        --add Microsoft.VisualStudio.Component.VC.CMake.Project `
        --add Microsoft.VisualStudio.Component.Windows11SDK.22621 `
    && del /q vs_buildtools.exe

WORKDIR C:\app
COPY . .

# Configure and build using the release preset
RUN C:\BuildTools\Common7\Tools\VsDevCmd.bat -arch=amd64 `
    && cmake --preset x64-release `
    && cmake --build out/build/x64-release

ENTRYPOINT ["C:\\app\\out\\build\\x64-release\\Tachyon.exe"]
CMD ["--mode", "live"]
