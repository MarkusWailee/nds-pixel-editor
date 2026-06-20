local terminal = "wa | ToggleTermExec clear && "
local command = table.concat({
	"cmake -B build",
	"-DCMAKE_TOOLCHAIN_FILE=$BLOCKSDS/cmake/BlocksDS.cmake",
	"-DCMAKE_EXPORT_COMPILE_COMMANDS=ON",
	"&& cmake --build build",
	"&& melonDS build/app.nds"
}, " ")

return {
	build = terminal .. command
}
