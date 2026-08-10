/*
 * ============================================================================
 *  CSC450 - Programming III
 *  Critical Thinking Assignment, Module 3
 *
 *  Program:   CSC450_CT3_Mod3.cpp
 *  Author:    Gerardo Fernandez
 *  Institution: Colorado State University Global
 *  Instructor: Dr. George
 *  Date:      August 9, 2026
 *
 *  Purpose:
 *      Prompt the user for three integer values and store each one in its own
 *      variable. For each variable, allocate a separate block of dynamic
 *      memory with the "new" operator and point an integer pointer at it.
 *      Display the contents of the three variables and the three pointers
 *      (both the address held by each pointer and the value it points to),
 *      then release every allocation with the "delete" operator and set the
 *      pointers to nullptr to avoid dangling references.
 * ============================================================================
 */

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

/*
 * readInteger
 * -----------
 * Prompts the user with the supplied label and returns a validated int.
 * If extraction fails (the user typed something that is not an integer) the
 * stream is cleared, the offending input is discarded, and the user is asked
 * again. This prevents the infinite-loop / garbage-value behavior that occurs
 * when cin is left in a failed state.
 */
int readInteger(const std::string& prompt)
{
    int value = 0;

    while (true)
    {
        std::cout << prompt;

        if (std::cin >> value)
        {
            // Discard anything left on the line (e.g. "12abc" -> keeps 12).
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        // Extraction failed: reset the stream and flush the bad input.
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Invalid entry. Please enter a whole number.\n";
    }
}

int main()
{
    std::cout << "==========================================================\n";
    std::cout << " CSC450 CT Module 3 - Dynamic Memory and Pointers\n";
    std::cout << " Gerardo Fernandez\n";
    std::cout << "==========================================================\n\n";

    // ---- Step 1: three ordinary (automatic storage) integer variables ----
    int firstValue  = readInteger("Enter the first integer value : ");
    int secondValue = readInteger("Enter the second integer value: ");
    int thirdValue  = readInteger("Enter the third integer value : ");

    // ---- Step 2: three integer pointers to dynamically allocated memory ----
    // Each "new int(...)" reserves one int on the free store and copies the
    // corresponding variable's value into it.
    int* firstPtr  = new int(firstValue);
    int* secondPtr = new int(secondValue);
    int* thirdPtr  = new int(thirdValue);

    // ---- Step 3: display variables and pointers ----
    std::cout << "\n----------------------------------------------------------\n";
    std::cout << " VALUES STORED IN THE VARIABLES\n";
    std::cout << "----------------------------------------------------------\n";
    std::cout << " firstValue  = " << firstValue  << '\n';
    std::cout << " secondValue = " << secondValue << '\n';
    std::cout << " thirdValue  = " << thirdValue  << '\n';

    std::cout << "\n----------------------------------------------------------\n";
    std::cout << " DYNAMIC MEMORY ALLOCATED WITH THE new OPERATOR\n";
    std::cout << "----------------------------------------------------------\n";
    std::cout << " firstPtr  holds address " << firstPtr
              << "  ->  value " << *firstPtr  << '\n';
    std::cout << " secondPtr holds address " << secondPtr
              << "  ->  value " << *secondPtr << '\n';
    std::cout << " thirdPtr  holds address " << thirdPtr
              << "  ->  value " << *thirdPtr  << '\n';

    std::cout << "\n----------------------------------------------------------\n";
    std::cout << " SIDE-BY-SIDE COMPARISON\n";
    std::cout << "----------------------------------------------------------\n";
    std::cout << " " << std::left  << std::setw(14) << "Variable"
              << std::right << std::setw(12) << "Value"
              << "   " << std::left << std::setw(12) << "Pointer"
              << std::right << std::setw(12) << "*Pointer" << '\n';
    std::cout << " " << std::string(50, '-') << '\n';
    std::cout << " " << std::left  << std::setw(14) << "firstValue"
              << std::right << std::setw(12) << firstValue
              << "   " << std::left << std::setw(12) << "firstPtr"
              << std::right << std::setw(12) << *firstPtr << '\n';
    std::cout << " " << std::left  << std::setw(14) << "secondValue"
              << std::right << std::setw(12) << secondValue
              << "   " << std::left << std::setw(12) << "secondPtr"
              << std::right << std::setw(12) << *secondPtr << '\n';
    std::cout << " " << std::left  << std::setw(14) << "thirdValue"
              << std::right << std::setw(12) << thirdValue
              << "   " << std::left << std::setw(12) << "thirdPtr"
              << std::right << std::setw(12) << *thirdPtr << '\n';

    // ---- Step 4: release the dynamic memory ----
    delete firstPtr;
    delete secondPtr;
    delete thirdPtr;

    // Setting the pointers to nullptr after delete prevents dangling pointers.
    firstPtr  = nullptr;
    secondPtr = nullptr;
    thirdPtr  = nullptr;

    std::cout << "\n----------------------------------------------------------\n";
    std::cout << " MEMORY CLEANUP\n";
    std::cout << "----------------------------------------------------------\n";
    std::cout << " All three dynamic allocations released with delete.\n";
    std::cout << " Pointers reset to nullptr.\n";
    std::cout << " firstPtr  is now " << (firstPtr  == nullptr ? "nullptr" : "NOT null") << '\n';
    std::cout << " secondPtr is now " << (secondPtr == nullptr ? "nullptr" : "NOT null") << '\n';
    std::cout << " thirdPtr  is now " << (thirdPtr  == nullptr ? "nullptr" : "NOT null") << '\n';

    std::cout << "\nProgram complete.\n";

    return 0;
}
