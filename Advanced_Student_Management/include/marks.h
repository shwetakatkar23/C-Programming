
#ifndef MARKS_H
#define MARKS_H

// Structure to store student marks
struct StudentMarks
{
    int studentID;

    float cProgramming;
    float dataStructures;
    float mathematics;
    float digitalElectronics;
    float computerNetworks;
};

// Marks management functions
void addMarks(void);
void viewMarks(void);
void calculateResult(void);

#endif

