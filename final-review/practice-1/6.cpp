Vector<string> allPaths(Grid<bool> &g) {
	Vector<string> paths;
	allPaths(g, GridLocation(0,0), "", paths);
	return paths;
}

void allPaths(Grid<bool> &g, GridLocation loc, string path, Vector<string> &paths) {
	if(loc == GridLocation(g.numRows()-1, g.numCols()-1)) {
		paths.add(path);
		return;
	}

	Vector<GridLocation> moves = {GridLocaiton(loc.row+1, loc.col), GridLocaiton(loc.row-1, loc.col), GridLocaiton(loc.row, loc.col+1), GridLocaiton(loc.row, loc.col-1)};
	string moveDirections = "snew";

	g[loc] = true;
	for(int i=0;i<4;i++) {
		GridLocation moveLoc = moves[i];
		char moveDir = moveDirections[i];
		if(g.inBounds(moveLoc) && !g[moveLoc]) {
			// can move
			allPaths(g, moveLoc, path + moveDir, paths);
		}
	}
	g[loc] = false;
}