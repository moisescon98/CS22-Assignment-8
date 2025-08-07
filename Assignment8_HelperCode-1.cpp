struct ListNode // ListNode is a struct, but remember, in C++ a struct, by convention, has no more than a single constructor function.
                // The C language has struct data types, but not classes. C++ has classes usually with additional member functions.
  {
     string value;		// Stores a triangleYYYYMMDDHHMMSS.txt file name
     ListNode *next;
     // Constructor
     ListNode(string value1, ListNode *next1 = nullptr) // Constructor function inside (inline in) the struct definition
     {
       value = value1;
       next = next1; // If the next1 parameter was not sent, it defaults to nullptr which is what we want for a queue, adds to the tail each time
     }
  };

//declare queue variables
    ListNode *fileQueueHead = nullptr; // Points to the head of the queue
    ListNode *fileQueueTail = nullptr; // Points to the tail of the queue

int main()
{
    string dirCmd = "dir /b triangle*.txt > Assignment8jobQueue.txt";

    // Define an input file object
    ifstream triangleFile;
    string fileName;    //used to store the string retrieved from each line of Assignment8jobQueue.txt
    string input;   //used to store user input when asked to continue
    size_t found;
    string fileLine;

    // Loop looking for triangle job files
    while(true)
    {
        // System call to find files
        system(dirCmd.c_str());

        //Open Assignment8jobQueue.txt to get names of triangle job files (will need to parse file names from this file)
        triangleFile.open("Assignment8jobQueue.txt");
        if (!triangleFile
            exit(1);
        //Use a stream extraction operator to read file names (store them in a queue)
        while(triangleFile >> fileLine)
        {
	   enqueue(fileLine);


	 } // end while more Triangle filenames in Assignment8jobQueue.txt file

	// The next "while" loop removes the head node in a loop until
    // there are no more nodes
    while (fileQueueHead != nullptr){
    fileName = dequeue();
	// Open and read the number in the file and call the function 		 	drawTriangle(number);
	// Delete the Triangle files after deleting from the queue so the
	//   program stops processing the files
    // string deleteCmd = "delete " + fileName
	// Comment out the delete system call while you are testing to be
	//   sure your program can find the files again and rebuild and
 	//   reprocess the queue
    }

  } //end while(true) loop
return0;
}

string dequeue (){;
    string fileName;
    ListNode *temp;
    fileName = fileQueueHead->.value;
    temp = fileQueueHead;
    // Update the head pointer
    fileQueueHead = fileQueueHead->next;
    delete temp;
}

void enqueue (string fileName){
     // The following code should go in the enqueue function
        ListNode *newNode = new ListNode(fileName);

	    // The enqueue function should update the current tail's next pointer to the new node's address
	   fileQueueTail->next=newNode;

	   // update the tail pointer
	   fileQueueTail = newNode;

    // end of the enqueue function (does not return a value since fileQueueTail is a global variable)

}
