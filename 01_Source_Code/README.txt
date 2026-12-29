TMR SOLUTIONS HUB - SCREENSHOT-STYLE MAIN MENU
=========================================
Data Structures Lab Term Project (C++11, VS Code / MinGW)

HOW THE THREE CODE FILES WORK
-----------------------------
1. main.cpp
   The starting point. Creates an Application object and calls app.run().

2. Application.h
   The application class: main/customer/admin menus, input, product
   management, requests, status tracking, and saving/loading text files.
   It includes DataStructures.h to access the four classes.

3. DataStructures.h
   Linked Lists, Binary Search Tree (BST), Queue and Stack, using our
   own nodes, pointers, new/delete, and basic functions.

The .h files are NOT programs that should be run separately. main.cpp
includes Application.h, which includes DataStructures.h.

START IN VS CODE
----------------
1. Extract this ZIP completely.
2. Use VS Code > File > Open Folder and select this folder.
3. Open Terminal > New Terminal. The terminal should show this folder.
4. Enter:

   g++ -std=c++11 main.cpp -o TMR.exe
   .\TMR.exe

   (With a PowerShell terminal, type the second command exactly as shown.)

No additional extensions or libraries are needed beyond your C++ compiler.
If g++ is not recognized, configure your MinGW compiler in Windows PATH.

DEMONSTRATION ACCOUNT
---------------------
Username: admin
Password: tmr123
These classroom-only credentials must not be used in a real system.

THE TWO DATA FILES
------------------
data/products.txt   - sample products, also stores product edits

data/requests.txt   - requests, reference IDs and request statuses

The text files are necessary for saving work after the program exits.
Each field occupies one line. Keep the data/ folder next to the code.
Do not mix the data files with the earlier original (non-simplified) ZIP.

To restart with a blank request list, open data/requests.txt and delete its
contents. To restore the six sample products, delete data/products.txt;
the program will recreate it if the data/ folder still exists.

HOW TO DEMONSTRATE THE FOUR STRUCTURES
--------------------------------------
Linked List:  Employee/Admin Login > Manage products > View all; add a product.
BST:          Explore Products & Services > View All Products (alphabetical);
              Explore > Search Products uses BST exact-name search.
Queue (FIFO): Main Menu > Request a Meeting / Submit Custom Requirements;
              Admin > View pending queue; Process next handles oldest first.
Stack (LIFO): Explore > View two different products, then choose
              Recently Viewed Products > Previous product.

Other functions: meeting requests, custom software requirements,
Track My Request, admin status updates, and basic statistics.

MENU NOTES
----------
The main menu intentionally opens customer features directly: there is no
separate Customer Portal entry. Search and recently viewed items are under
Explore Products & Services. Admin access still requires a password.

The menu uses short ANSI color codes for teal and gray headings. VS Code
integrated terminal supports these codes. If color is not supported by an
older terminal, the application logic still works.

Submit Custom Requirements is for someone who wants a new software system
not listed in the catalogue (e.g., a tailor-made shop inventory program).
They enter their name, phone and requirements and receive a tracking ID.

LIMITS
------
- This is a local, single-user university project, not a deployed website.
- Preferred meeting dates are only recorded, not booked on a real calendar.
- Public tracking only shows the request reference, type, and status.
- Use fake names and phone numbers for class demonstration.
- This code is C++11 and uses basic functions, class/struct, loops, switch,
  if/else, getline, file streams and manual data structures.

DOCUMENTATION NOTE
------------------
The earlier project report describes the original file format with a
version header and quoted fields. This version uses one field per line.
Update that description and the main menu in the report before final submission.
