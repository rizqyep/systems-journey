#include <iostream>
#include <list>

void printList(std::list<int>& listData){
    for(std::list<int>::iterator it = listData.begin(); it != listData.end(); it++){
        // "it" will return pointer of each item,
        // so we need to derefernce it to see the value
        std::cout << *it << std::endl;
    }
}

void insertPlayerIntoOrderedList(int newPlayerRating, std::list<int>& playersByRating){
    for(std::list<int>::iterator it = playersByRating.begin(); it != playersByRating.end() ; it++){
        if(*it > newPlayerRating){
            playersByRating.insert(it, newPlayerRating);
            return;
        }
    }
    playersByRating.push_back(newPlayerRating);
}

int main(){

    std::list<int> playerRatings = {2,9,6,7,3,1,4,8,3,2,9};
    std::list<int> beginners;
    std::list<int> pros;

    std::list<int>::iterator it = playerRatings.begin();

    for(it ; it != playerRatings.end(); it++){
        int rating = *it;
        if(rating >= 1 && rating <=5){
            insertPlayerIntoOrderedList(rating, beginners);
        }else{
            insertPlayerIntoOrderedList(rating, pros);
        }
    }

    std::cout << "Beginners : " << std::endl;
    printList(beginners);

    std::cout << "Pros : " << std::endl;
    printList(pros);

    return 0;
}

// // Basic Lists code here :
// void printList(std::list<int>& listData){
//     for(std::list<int>::iterator it = listData.begin(); it != listData.end(); it++){
//         // "it" will return pointer of each item,
//         // so we need to derefernce it to see the value
//         std::cout << *it << std::endl;
//     }
// }

// int main(){
//     std::list<int> listOfInt;

//     // adding to the back of the list
//     listOfInt.push_back(5);
//     listOfInt.push_back(6);
//     listOfInt.push_front(4);
//     // it should show 4, 5, 6
//     printList(listOfInt);

//     std::cout << "After deleting begin" << std::endl;
//     // deleting from list, easy
//     listOfInt.erase(listOfInt.begin());
//     printList(listOfInt);

//     return 0;
// }
