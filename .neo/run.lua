local terminal = "wa | ToggleTermExec clear && "

return {
	build = terminal .. "make clean && make COMPDB=1 && melonDS ./app.nds",
}
