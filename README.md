# Cars: Fast as Lightning UHD Fix
 
The game cannot render correctly when resolution is not 1920x1080 and width/height ratio between 1.74 and 1.80.  
This patch simply cut some height to ensure width/height is higher than 1.80 to make it render correctly.  

## Usae
Compile with [Detours 4](https://github.com/microsoft/Detours) and put version.dll in sideloaded game directory.  

