#pragma once


struct Cell { 
    int x; 
    int y; 

};

struct Vector2i { 
    int x; 
    int y; 

    //TODO Overload en float OU Template Vector2 <int>
};

struct Vector2f { 
    float x; 
    float y; 

};

struct Vector3i { 
    int x; 
    int y;
    int z;

    //TODO Overload en float OU Template Vector2 <int>
};

struct Vector3f { 
    float x; 
    float y;
    float z;

};


// bool operator==(const Cell& object1, const Cell& object2) {
//     return (object1.x == object2.x) && (object1.y == object2.y); 
// }

// bool operator!=(const Cell& object1, const Cell& object2) {
//     return !(object1 == object2);
// }