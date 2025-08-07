/*
STUDENT NAME: Moises Concepcion           CS-22 Data Structures and Algorithms
SEMESTER: Fall 2024                                PROFESSOR THURSTON
SECTION: CS22 - 71893
ASSIGNMENT 8
--------------------------------------------------------------------------------------------------
This program shell includes code that checks for job files in the current directory. The program shell
includes a Windows system call to get a directory listing of the files in the current directory matching
the file name "Triangle*.txt" and will save the results in a text file that looks like
this: Assignment8JobQueue.txt Download Assignment8JobQueue.txt

Your program will parse (read and search through) the file resulting from the Windows system call
(call it Assignment8JobQueue.txt) listing all the files in the current directory that start with
"triangle" and end with ".txt". The C++ function "getline" is useful for this. Place these file names
in a queue implemented as a linked list since you won't know how many files are in the directory.

Once you know the names of the files you will open them one by one by dequeueing the file names from
the queue, read the user input saved in the file, and draw the triangle using code you wrote or modified
from prior assignments

IMPORTANT: If this were an actual job processing program it would rename the input file after processing
so the program would not process it again. You can rename the files in your program but it is not required.

The only output to the screen should be the triangles being drawn as the program processes the job queue.
You can call the Windows sleep() C++ function in Program 2 in between displaying lines of the triangle to
slow down the drawing which will lengthen the time it takes to process the queue, allowing you an
opportunity to replenish the queue using Program 1 or manually renaming the files to allow your program
to "find" them again.  (While debugging the program it may be helpful to output/display the name  of each
file before you execute drawing the triangle with the number of lines specifies in the file. Then comment
out this code before submitting.)

Once you've processed all the job files in the queue the program should loop back to the system call to
look for more files.  If no files are found, the program should display a message "waiting for more files"
and then use a "sleep(1000)" command to pause between checking for more files and redisplaying the
"waiting for more files..." message.

While Program 2 is running in one console window you should run Program 1 in another window and create
additional job files for Program 2 to process.
---------------------------------------------------------------------------------------------------
*/


// libraries
#include <fstream>
#include <iostream>
#include <stdlib.h>
#include <string>
#include <Windows.h>
#include <conio.h>
#include <ctime>

using namespace std;


struct ListNode // ListNode is a struct, but remember, in C++ a struct, by convention, has no more than a single constructor function.
                // The C language has struct data types, but not classes. C++ has classes usually with additional member functions.
  {
     string value;		// Stores a triangleYYYYMMDDHHMMSS.txt file name
     ListNode* next;
   ListNode(const string& val, ListNode* nextNode = nullptr) : value(val),
   next(nextNode) {}
};
//declare queue variables
    ListNode* fileQueueHead = nullptr; // Points to the head of the queue
    ListNode* fileQueueTail = nullptr; // Points to the tail of the queue

    void enqueue (const string& filename){
     // The following code should go in the enqueue function
        ListNode* newNode = new ListNode(filename);
        if (!fileQueueTail) {
            fileQueueHead = fileQueueTail = newNode;
        } else {
	    // The enqueue function should update the current tail's next pointer to the new node's address
	   fileQueueTail->next=newNode;

	   // update the tail pointer
	   fileQueueTail = newNode;

    // end of the enqueue function (does not return a value since fileQueueTail is a global variable)

        }
    }

    string dequeue (){;
   if (!fileQueueHead) return "";  // Queue is empty
   ListNode* temp = fileQueueHead;
    string filename = fileQueueHead->value;
    // Update the head pointer
    fileQueueHead = fileQueueHead->next;
    if (!fileQueueHead) fileQueueTail = nullptr;  // Queue is empty
    delete temp;
    return filename;
}

bool isQueueEmpty() {
    return fileQueueHead == nullptr;
}

// Prototypes

int getTriangleLines();
void writeJobFile(int lines);
void drawTriangle(int lines);

int main()
{
    int choice = 0;
    // Format a DOS system command string
    string dirCmd = "dir /b triangle*.txt > Assignment8jobQueue.txt";

    while (true) {
        cout << "CS22 ASSIGNMENT 8: Processing Job Queue" << endl;
        cout << "***************************************" << endl;
        cout << "[1]  Create Job Files" << endl;
        cout << "[2]  Process Job Queue" << endl;
        cout << "[99] Quit" << endl << endl;

        cout << "ENTER A CHOICE ABOVE: ";
        cin >> choice;
        cout << "\n\n\n";

        switch (choice) {
        case 1: {
            // Create triangle job files
            int lines = getTriangleLines();
            writeJobFile(lines);
            break;
        }
        case 2: {
            // Process job files
            while (true) {
                // System call to find files
                system(dirCmd.c_str());

                // Open Assignment8JobQueue.txt to get names of triangle job files
                ifstream queueFile("Assignment8JobQueue.txt");
                if (!queueFile) {
                    cout << "No files to process. Waiting for more files..." << endl;
                    Sleep(100);
                    continue;  // Restart loop
                }

    // Define an input file object

    string fileName; //used to store the string retrieved from each line of Assignment8jobQueue.txt



    // Loop looking for triangle job files
   while (getline(queueFile, fileName)) {
                    enqueue(fileName);
                }
                queueFile.close();

                // Process files in the queue
                while (!isQueueEmpty()) {
                    string currentFile = dequeue();
                    ifstream jobFile(currentFile);

                    if (jobFile) {
                        int lines;
                        jobFile >> lines;
                        jobFile.close();

                        cout << "Processing: " << currentFile << endl;  // Debugging info
                        drawTriangle(lines);

                        // Optional: Rename or delete the file after processing
                        string renameCmd = "rename " + currentFile + " processed_" + currentFile;
                        system(renameCmd.c_str());
                    } else {
                        cout << "Failed to open " << currentFile << endl;
                    }
                }

                if (isQueueEmpty()) {
                    cout << "No files in the queue. Waiting for more files..." << endl;
                    Sleep(100);
                }
            }
            break;
        }
        case 99:
            exit(0);
        default:
            cout << "Invalid choice. Try again!" << endl;
        }

        Sleep(100);
        system("CLS");  // Clear the screen
    }

    return 0;
}

/************************************************************
 *                        getTriangleLines                  *
 * Function to get the number of lines for the triangle     *
 * Prompt the user to enter the number of lines to draw the *
 * triangle                                                 *
 ************************************************************/
int getTriangleLines() {
    int lines; //variable to store the user's input
    cout << "Enter the number of lines for the triangle: "; //prompt the user to select desired value of lines
    cin >> lines; //captures the user's input value
    return lines;
}

/************************************************************
 *                        writeJobFile                      *
 * Function to write the triangle job file                  *
 ************************************************************/
void writeJobFile(int lines) {
    time_t rawTime;
    struct tm* timeinfo;
    char timeStr[15];

    time(&rawTime);
    timeinfo = localtime(&rawTime); //converts this raw time into a readable structure
    strftime(timeStr, sizeof(timeStr), "%Y%m%d%H%M%S", timeinfo); //format the time into a string

    string fileName = "triangle" + string(timeStr) + ".txt";
    ofstream outFile(fileName); //create and open the file with generated name
    if (!outFile) {
        cerr << "Error creating job file!" << endl; // print message if file fails to open
        return;
    }
    outFile << lines; //the value of lines is written to file
    outFile.close(); //close the file after writing

    cout << "Job file created: " << fileName << endl; //message to print if the file is created successfully
}

/************************************************************
 *                        drawTriangle                      *
 * Function description                                     *
 * Draw triangle using '*' character                        *
 * Triangle should look like the image below, will have     *
 * the number of lines specified by the user                *
 *  *                                                       *
 *  **                                                      *
 *  ***                                                     *
 *  ****                                                    *
 *  *****                                                   *
 *                                                          *
 ************************************************************/
void drawTriangle(int lines)
{
   int i,j;
    for (i=1; i<lines; i++)
    {
        for (j=0; j<i; j++)
        {
            Sleep(100);              // Make the Sleep parameter larger or smaller if you'd like
            cout << "*";
        }
        cout << "\n";

    }
}
