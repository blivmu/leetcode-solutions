/*

Intuition
Building up the front part and deleting from the back part as we loop throughout the array linearly from front to back and stopping at each index to calculate the averages of the two parts at the current index.

Approach
At first I decided I would just stop at each index and calculate the sum of each side (front and back of the index) by looping through the whole array again... for every single index... i don't recommend :c

Complexity
Time complexity: 
O(2n) (two 1-D loops throughout the whole array)

Space complexity: 
90th percentile? not that much surprisingly

*/

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        
        // the tracking variable to be returned at end of function
        int indexOfSmallestAvg = 0;
        // size of array
        int arrSize = nums.size();

        // quick edge-case check for sets of only 1 number
        if(arrSize == 1){
            return 0;
        }

        // initialize "lowestDiff" to the max value of long long (lowestDiff will be used to track the currently-found-lowest difference in the averages)
        long long lowestDiff = numeric_limits<long long>::max();

        // initialize the counter var. for the front part's current total to 0
        long long frontTotal = 0;

        // and the same for the back part's current total, BUT initialize it to the combined sum of EVERY value in the array
        long long backTotal = 0;
        for(int i = 0; i < arrSize; i++){
            backTotal += nums[i];
        }


        // looping through each index in the array "nums":
        for(int i = 0; i < arrSize; i++)
        {

            // add the new number being added into the front's total (at index [i] in "nums")
            frontTotal += nums[i];
            // divide that new total by the new # of total front values (i + 1) to get the new average
            long long frontAvg = frontTotal / (i + 1);

            // remove that new number that was added to the front part from the back's total
            backTotal -= nums[i];
            // get its average (if the current index number "i" + 1 is equal to the # of all numbers in the set, then the back part will have 0 values left in it, with an average value of 0, so to avoid a divide-by-zero error, check for that first)
            long long backAvg = 0;
            if((i + 1) != arrSize){
                backAvg = backTotal / (arrSize - (i + 1));
            }

            // get the difference between the front and back parts' averages
            long long diffOfAvgs = frontAvg - backAvg;

            // get the absolute value of that difference by checking if the difference is negative and flipping its sign if it is
            if(diffOfAvgs < 0){
                diffOfAvgs *= -1;
            }

            // if the current (absolute) diff. is less than the previously-found lowest diff., then the new lowest diff. is this current diff. AND track the current index # where this new lowest diff. emerges
            if(diffOfAvgs < lowestDiff){
                lowestDiff = diffOfAvgs;
                indexOfSmallestAvg = i;
            }


        }


        return indexOfSmallestAvg;
    }
};
