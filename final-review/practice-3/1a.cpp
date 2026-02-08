#include <iostream>
#include <vector>

using namespace std;

void printTriplets(vector<int> vec, int targetSum, vector<int>& nums) {

    if (nums.size() == 3) {
        int sum = 0;
        for (int n : nums) {
            sum += n;
        }
        if (sum <= targetSum) {
            // print vector content similar to << nums
            cout << "{";
            for (int i = 0; i < nums.size(); i++) {
                cout << nums[i];
                if (i + 1 < nums.size()) cout << ", ";
            }
            cout << "}" << endl;
        }
        return;
    }

    for (int i = 0; i < vec.size() ; i++) {   // your original line
        nums.push_back(vec[i]);

        // vec.subList(i+1, vec.size()-i-1) converted literally → use vector slice
        vector<int> sub(vec.begin() + (i + 1), vec.begin() + (i + 1) + (vec.size() - i - 1));

        printTriplets(sub, targetSum, nums); // your call (missing targetSum originally)

        nums.pop_back();
    }
}

void printTriplets(vector<int> vec, int targetSum) {
    vector<int> nums;
    printTriplets(vec, targetSum, nums);
}



int main() {
    int N, targetSum;
    cin >> N >> targetSum;

    vector<int> vec(N);
    for (int i = 0; i < N; ++i) {
        cin >> vec[i];
    }

    printTriplets(vec, targetSum);

    return 0;
}
