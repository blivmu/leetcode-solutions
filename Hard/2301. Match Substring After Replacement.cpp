class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {


        if(sub.length() > s.length()){
            return false;
        }

        bool canBeSubstring = false;
        int subLastIndex = sub.length() - 1;

        // make a 2-D (sizes = 123) of booleans, to map whether or not each char is allowed to change into another based on "mapping" (index = ASCII values)
            // [48-57] = digits "0" to "9"
            // [65-90] = uppercase letters "A" - "Z"
            // [97-122] = lowercase letters "a" - "z" 
        bool canChangeTo[123][123];
        // this array, arr[i][j] will work like this:
            // i = the ASCII value of the char present in "sub"
            // j = whether or not the possible other chars that char in "sub" can be changed to

        // looping thru each [old, new] in "mappings":
        for(int i = 0; i < mappings.size(); i++){
            // get the ASCII value of the "old"
            int firstCharASCII = int(mappings[i][0]);
            // now get the ASCII of "new"
            int secondCharASCII = int(mappings[i][1]);
            // in the [i] in canChangeTo, go to the index = the "old" ASCII value, and then in the respective [j] (the boolean) at the ASCII value of the "new", set it to "true"
            canChangeTo[firstCharASCII][secondCharASCII] = true;
        }

        // now, looping thru each char in the "s" string, where we treat each [i] char as the START to be checked from for substring: meaning we end this loop when (i + sub's length) becomes greater than the total length of "s"
        for(int i = 0; (i + sub.length()) <= s.length(); i++)
        {

            // create bool var. that is initialized to whether the current [i] in "s" is already the same char as the first char in "sub"
            bool validFirst = (s[i] == sub[0]) ? true : false;

            // if curr. [i] in "s" is NOT ALREADY the same char as first char in "sub", then check if the first char in "sub" can be changed to be equal
            if(!validFirst){

                // get ASCII of the first char in "sub"
                int aaa = int(sub[0]);
                // get ASCII of the current char in "s" being checked
                int bbb = int(s[i]);

                // if the 2-D boolean array "canChangeTo[i][j]", at i = the ASCII of the first char in "sub" and j = the ASCII of the char at the curr. "i" in "s" is true, then validFirst = true
                if(canChangeTo[aaa][bbb] == true){
                    validFirst = true;
                }
            }

            // if the first char of "sub" isn't/can't be changed into the char at s[i], then no possible substring can be built starting from this [i] in "s"

            // if the first char IS valid, then run the following, which stops here at "i" in "s" and checks to see if every subsequent char in "s" matches with the "sub" or if "sub" could be changed into it (otherwise, skip to next iteration of loop):
            if(validFirst)
            {
                
                // initialize int "k" to the current "i" + 1
                int k = i + 1;
                // initialize "validSubstring" to "true" (this will be returned later on, and if the checking later finds invalid substring, then it becomes false, otherwise assume true until then)
                bool validSubstring = true;

                // looping through BOTH the chars in "s" and "sub" side-by-side until the end of "sub":
                for(int j = 1; j < sub.length(); j++){

                    // check if the current, next char in "s" and "sub" are the same
                    bool validCurr = (s[k] == sub[j]) ? true : false;

                    // if not, then check if the "sub" char can be changed to the "s" char:
                    if(!validCurr){

                        // get the ASCII of the the two curr. chars being checked:
                        int ASCIIofCurr = int(sub[j]);
                        int s_ASCII = int(s[k]);

                        // check if the "sub" char can be changed into the "s" char using the 2-D boolean array using their respective ASCII values as the indices:

                        // if not, then this is not a valid substring, so break early out of the loop after setting "validSubstring" to false
                        if(canChangeTo[ASCIIofCurr][s_ASCII] == false){
                            validSubstring = false;
                            break;
                        // otherwise, set validCurr to true, and continue with this iteration's function
                        } else{
                            validCurr = true;
                        }

                    }

                    // if the current two chars in "sub" & "s" are valid and can map to each other, then increment "k" (for the "s" string) and continue to the next iteration of the loop
                    if(validCurr){
                        k++;
                        continue;
                    }
                    // otherwise, set "validSubstring" to false and break out of loop early
                    else{
                        validSubstring = false;
                        break;
                    }

                }

                // if valid substring is found here, then return "true"
                if(validSubstring == true){
                    return true;
                }

            }


        }   // end of outer-most loop (i++ thru each "s" char)


        // if the function never returned "true" as it ends, then return "false" as "sub" was not ever found to be a valid substring within "s"
        return false;

    }   // end of function definition

};
