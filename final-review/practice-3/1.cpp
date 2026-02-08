void printTriplets(Vector<int>vec, int targetSum) {
	Vector<int> nums;
	printTriplets(vec, targetSum, nums);
}

void printTriplets(Vector<int>vec, int targetSum, Vector<int>&nums) {
	if(nums.size() == 3) {
		int sum=0;
		for(int n: nums) {
			sum+=n;
		}
		if(sum <= targetSum) {
			cout << nums << endl;
		}
		return;
	}

	for(int i=0;i<vec.size();i++) { [0,1,2,3,4]
		nums.add(vec[i]);
		printTriplets(vec.subList(i+1, vec.size()-i-1), nums) // TODO: CHECK INDEX BOUNDS - OK
		nums.remove(nums.size()-1);
	}
}