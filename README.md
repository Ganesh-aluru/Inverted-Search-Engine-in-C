# 🔍 **Inverted Search Project in C**

---

## 🧾 **Project Overview**

The **Inverted Search** project is implemented in **C language** to create, manage, and search a word-based database across multiple text files.  
It uses **Hashing** and **Linked Lists** to store and retrieve words efficiently — just like a **mini search engine index** 🧠.

---

## 🚀 **Features**

✅ **Create Database** – Reads multiple `.txt` files, extracts all words, and builds a searchable hash database.  
👁️ **Display Database** – Shows all words with the list of files and their occurrence counts.  
🔎 **Search Word** – Searches a word across all files and displays results instantly.  
💾 **Save Database** – Saves the current in-memory hash data into a backup `.txt` file.  
🔄 **Update Database** – Updates the database when new files are added.  
⚠️ **Validation** – Ignores duplicates, empty files, or files with invalid extensions.

---

## 🧠 **Data Structures Used**

### 🧩 **1️⃣ Hash Table**
Used to map the first character of a word to an index.

| Index | Description        |
|:------:|:-------------------|
| 0–25   | Lowercase letters (a–z) |
| 26     | Digits (0–9)       |
| 27     | Special characters |

```c
typedef struct hash
{
    struct main_node *link;
} hash_t;

📦 2️⃣ Main Node (Word Node)
Each node stores:

The word

Count of files containing it

Pointer to sublist (files)

Pointer to next word


typedef struct main_node
{
    char word[50];
    int file_count;
    struct sub_node *s_link;
    struct main_node *m_link;
} main_t;

📄 3️⃣ Sub Node (File Node)
Stores filename and word count within that file.


typedef struct sub_node
{
    char file_name[30];
    int word_count;
    struct sub_node *sub_link;
} sub_t;

🗂️ 4️⃣ File List Node
Stores the names of all validated input files.


typedef struct Slist
{
    char str[30];
    struct Slist *f_link;
} Slist;

📁 Project Folder Structure

PROJECT_2/
├── main.c
├── create_database.c
├── validate_files.c
├── display.c
├── search.c
├── save.c
├── update.c
├── main.h
├── Makefile
└── README.md

⚙️ How to Compile and Run
🧰 Step 1 – Compile the project
bash
make

▶️ Step 2 – Run the executable
bash
./Invert_search f1.txt f2.txt f3.txt f4.txt

🧭 Step 3 – Choose options
markdown

1. Create Database
2. Display
3. Search
4. Save
5. Update
6. Exit

🧪 Sample Output

File f1.txt is added successfully
File f2.txt is added successfully
File f3.txt is added successfully
Error: File 'f4.txt' cannot be opened or doesn't exist.
File f6.txt is added successfully

1. Create
2. Display
3. Search
4. Save
5. Update
6. Exit
Choose the option: 1

Database created successfully ✅
💾 Saved Database Format
When you use Save, the data is written as:


#0;apple;2;f1.txt;3;f2.txt;5;#
#1;banana;1;f2.txt;4;#
📘 Format:
#Index;Word;FileCount;FileName;WordCount;FileName;WordCount;#

🧩 Logic Flow
File Validation → Ensures files are valid, non-empty .txt files.

Database Creation → Reads words, hashes them, and creates main & sub linked lists.

Display → Prints all data stored in the hash table.

Search → Finds and displays occurrences of a word.

Save / Update → Exports or refreshes the database.

🔢 Sample Hash Indexing Logic

int index = tolower(buffer[0]) % 'a';
if (index > 25)
{
    if (isdigit(buffer[0]))
        index = 26;
    else
        index = 27;
}

💡 Future Improvements
✨ Add a delete word option
✨ Add timestamp-based file update detection
✨ Improve search using binary search inside lists
✨ Add colored terminal output for better readability

👨‍💻 Author
👋 Ganesh A
📫 Project Developed in C using File Handling, Hashing & Linked Lists.

🏁 Conclusion
The Inverted Search Project efficiently demonstrates how to use Hash Tables and Linked Lists together to build a text indexing and search system from scratch.
It serves as a strong foundation for learning search engines, text analysis, and data structure applications in C. 🚀

