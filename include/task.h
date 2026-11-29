#pragma once

struct TTask {
    int id;                 
    int processorsRequired; 
    int duration;           
    int remainingTime;      

    TTask(int _id = 0, int _procs = 1, int _duration = 1)
        : id(_id), processorsRequired(_procs), duration(_duration), remainingTime(_duration) {
    }
};
