bool isUniqueSolution(Vector<GridLocation> circles) {
	Set<double> distances;

	for(int i=0;i<circles.size();i++) {
		for(j=i+1;j<circles.size();j++) {
			// compare circles[i] and circles[j], store distances in set
			double dist = euclidianDistance(circles[i], circles[j]);
			if(distances.contains(dist)) {
				return false;
			} else {
				distances.add(dist);
			}
		}
	}

	return true;
}

void findUniqueDistancesHelper(
		const int n,
		Vector<GridLocation> &circles,
		Set<Vector<GridLocation>> &solutions,
		int row,
		int col
	) {
	if(!isUniqueSolution(circles)) {
		return;
	}

	if(circles.size() == n) {
		solutions.add(circles);
		return;
	}

	int newRow = row;
	int newCol = col+1;
	if(newCol == n) {
		newRow++;
		newCol = 0;
	}

	if(newRow == n) {
		return;
	}

	circles.add({row, col});
	findUniqueDistancesHelper(n, circles, solutions, newRow, newCol);
	circles.remove(circles.size()-1);
	findUniqueDistancesHelper(n, circles, newRow, newCol);

}