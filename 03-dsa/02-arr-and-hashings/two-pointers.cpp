#include <iostream>
#include <vector>
#include <string>
#include <set>

int getLongestSubString(std::string text){
    int l = 0;
    int longest = 0;
    std::set<char> charSet = {};

    for(int r = 0 ; r < text.length(); r++){
        while(charSet.count(text[r])){
            std::cout << "l " << l << "text[l] " << text[l] << std::endl;
            charSet.erase(text[l]);
            l++;
        }
        charSet.insert(text[r]);
        int currentLen = r - l + 1;
        if (currentLen > longest) {
            longest = currentLen;
        }

    }

    return longest;
}


int main (){
    std::string text = "abccabfde";
    int longestSubstring = getLongestSubString(text);
    std::cout << "Longest substring count " << longestSubstring;
    return 0;
}

// // remove duplicates, with same direction two p's
// std::vector<int> removeDuplicates(std::vector<int> nums){
//     if(nums.size() <=1){
//         return nums;
//     }

//     int slow = 0;
//     int fast = 1;

//     while(fast < nums.size()){
//         if(nums[fast] == nums[slow]){
//             fast++;
//         } else if (nums[fast] != nums[slow]){
//             slow++;
//             nums[slow] = nums[fast];
//         }
//     }

//     return std::vector<int>(nums.begin(), nums.begin() + slow + 1);
// }

// // first iter
// // nums[0] == nums [1]
// // hence , fast = 2

// // second iter
// // nums[0] != nums[3]
// // hence, slow = 1
// // nums[1] = 2








// //implement two sum in sorted vec
// std::vector<int> twoSum(std::vector<int> nums, int target){
//     int left = 0;
//     int right = nums.size() - 1;

//     while(left != right){
//         int result = nums[left] + nums[right];
//         if (result == target){
//             return {left, right};
//         }
//         if(result > target){
//             right--;
//         }else{
//             left++;
//         }
//     }

//     return {};
// }

// int main(){
//     int target = 8;
//     std::vector<int> nums = {1,2,3,5,8,18};
//     std::vector<int> results = twoSum(nums, target);
//     std::cout << "Result: ";
//        for (int index : results) {
//            std::cout << index << " ";
//        }
//        std::cout << std::endl; // Output: Result: 2 3
//     return 0;
// }
