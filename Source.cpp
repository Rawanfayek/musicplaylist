#include <iostream>
#include <string>
#include <fstream>              //this library let us read and write files
#include <ctime>               //this library let us use time
using namespace std;
int mode = 3; // 1 = Queue  // 2 = Stack // 3 = Linked List (original behavior)
struct Song {
    string title;
    string artist;
    float duration;
    int rating;
    Song* next;
};
struct Playlist {
    time_t creationDate;      //creation date
    string name;
    int songCount;  //how many songs in a playlist
    Song* headSong;  //pointer to first song in the playlist
    Playlist* next;
};
Playlist* headPlaylist = nullptr;   //pointer to head of the playlist

time_t getCurrentTime() {              //this function is for getting the current date
    return time(0);
}
void createPlaylist()      // this function is for creating a new playlist (it will ask the user for the name of the playlist and then create it and add it to the list of playlists)
{
    string name;
    cout << "Enter playlist name: ";
    getline(cin, name);

    Playlist* newP = new Playlist;
    newP->name = name;
    newP->songCount = 0;
    newP->headSong = nullptr;
    newP->next = nullptr;

    if (headPlaylist == nullptr)
    {
        headPlaylist = newP;
    }
    else
    {
        Playlist* temp = headPlaylist;
        while (temp->next != nullptr)
            temp = temp->next;

        temp->next = newP;
    }

    cout << "Playlist created!\n";
}
Playlist* selectPlaylist()    // this function is for selecting a playlist to perform operations on it
{
    string name;
    cout << "Enter playlist name: ";
    getline(cin, name);

    Playlist* temp = headPlaylist;

    while (temp != nullptr)
    {
        if (temp->name == name)
            return temp;

        temp = temp->next;
    }

    cout << "Playlist not found!\n";
    return nullptr;
}
void addSong(Playlist* playlist)
{
    if (playlist == nullptr)
    {
        cout << "error:playlist doesn't exist.\n";
        return;
    }

    string title, artist;
    float duration;
    int rating;

    cout << "Enter song title: ";
    getline(cin, title);

    cout << "Enter artist name: ";
    getline(cin, artist);

    cout << "Enter duration (in minutes): ";
    cin >> duration;
    while (duration <= 0)
    {
        cout << "invalid duration.enter again:";
        cin >> duration;
    }

    do {
        cout << "Enter rating (1 to 5): ";
        cin >> rating;
    } while (rating < 1 || rating > 5);

    cin.ignore();

    Song* newSong = new Song{ title, artist, duration, rating, nullptr };

    // ================= STACK MODE =================
    if (mode == 2)
    {
        newSong->next = playlist->headSong;
        playlist->headSong = newSong;
        playlist->songCount++;

        cout << "Pushed to stack.\n";
        return;
    }

    // ================= QUEUE + LINKED LIST =================
    if (playlist->headSong == nullptr)
    {
        playlist->headSong = newSong;
    }
    else
    {
        Song* temp = playlist->headSong;
        while (temp->next != nullptr)
        {
            temp = temp->next;
        }
        temp->next = newSong;
    }

    playlist->songCount++;
}
void insertSong(Playlist* playlist)    // this function is for inserting a new song at a specific position in the playlist 
{
    if (playlist == nullptr)
    {
        cout << "playlist doesn't exist.\n";
    }
    string title, artist;
    float duration;
    int rating, position;
    cout << "Enter song title: ";
    getline(cin, title);
    cout << "Enter artist name: ";
    getline(cin, artist);
    cout << "Enter duration (in minutes): ";
    cin >> duration;
    while (duration <= 0)
    {
        cout << "invalid duration.enter again:";
        cin >> duration;
    }
    do
    {
        cout << "Enter rating (1 to 5): ";
        cin >> rating;
    } while (rating < 1 || rating>5);

    cout << "Enter position to insert (0 for beginning): ";
    cin >> position;
    cin.ignore();
    Song* newSong = new Song{ title, artist, duration, rating, nullptr };
    if (position == 0)
    {
        newSong->next = playlist->headSong;
        playlist->headSong = newSong;
    }
    else
    {
        Song* temp = playlist->headSong;

        for (int i = 0; i < position - 1 && temp != nullptr; i++)
        {
            temp = temp->next;
        }

        if (temp == nullptr)
        {
            cout << "Invalid position\n";
            return;
        }

        newSong->next = temp->next;
        temp->next = newSong;
    }

    playlist->songCount++;
}
// display songs
void displaySongs(Playlist* playlist)  // this function is for printing the details of each song in the playlist
{
    Song* temp = playlist->headSong;
    int i = 0;

    if (temp == nullptr)
    {
        cout << "No songs in playlist\n";
        return;
    }

    while (temp != nullptr)
    {
        cout << (i + 1) << ". "
            << "  Artist: " << temp->artist
            << " -> Duration: " << temp->duration << " min"
            << " -> Rating: " << temp->rating << endl;

        temp = temp->next;
        i++;
    }
}
void swapSongs(Song* a, Song* b)
{
    swap(a->title, b->title);
    swap(a->artist, b->artist);
    swap(a->duration, b->duration);
    swap(a->rating, b->rating);
}

Song* getTail(Song* cur)
{
    while (cur != nullptr && cur->next != nullptr)
        cur = cur->next;
    return cur;
}

Song* partition(Song* head, Song* end)
{
    int pivot = end->rating;
    Song* i = head;

    for (Song* j = head; j != end; j = j->next)
    {
        if (j->rating > pivot)   // descending order
        {
            swapSongs(i, j);
            i = i->next;
        }
    }

    swapSongs(i, end);
    return i;
}

void quickSortRec(Song* head, Song* end)
{
    if (head == nullptr || head == end || head == end->next)
        return;

    Song* pivot = partition(head, end);

    quickSortRec(head, pivot);
    quickSortRec(pivot->next, end);
}

void quickSort(Playlist* playlist)
{
    Song* tail = getTail(playlist->headSong);
    quickSortRec(playlist->headSong, tail);
}
void heapify(Song arr[], int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left].rating > arr[largest].rating)
        largest = left;

    if (right < n && arr[right].rating > arr[largest].rating)
        largest = right;

    if (largest != i)
    {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void simpleHeapSort(Song arr[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i >= 0; i--)
    {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}
void heapSort(Playlist* playlist)
{
    int n = playlist->songCount;
    if (n <= 1) return;

    Song* temp = playlist->headSong;
    Song* arr = new Song[n];

    for (int i = 0; i < n; i++)
    {
        arr[i] = *temp;
        temp = temp->next;
    }

    simpleHeapSort(arr, n);

    temp = playlist->headSong;
    for (int i = 0; i < n; i++)
    {
        temp->title = arr[i].title;
        temp->artist = arr[i].artist;
        temp->duration = arr[i].duration;
        temp->rating = arr[i].rating;
        temp = temp->next;
    }

    delete[] arr;
}
void insertionSort(Playlist* playlist)   // this function is for sorting the songs in the playlist based on their rating using insertion sort algorithm
{
    Song* sorted = nullptr;
    Song* current = playlist->headSong;

    while (current != nullptr)
    {
        Song* next = current->next;

        if (sorted == nullptr || sorted->rating <= current->rating)
        {
            current->next = sorted;
            sorted = current;
        }
        else
        {
            Song* temp = sorted;

            while (temp->next != nullptr &&
                temp->next->rating > current->rating)
            {
                temp = temp->next;
            }

            current->next = temp->next;
            temp->next = current;
        }

        current = next;
    }

    playlist->headSong = sorted;
}
Song* searchSong(Playlist* playlist)   // this function is for searching for a song in the playlist by its title and printing its details if found
{
    string title;
    cout << "Enter song title to search: ";
    getline(cin, title);

    Song* temp = playlist->headSong;

    while (temp != nullptr)
    {
        if (temp->title == title)
        {
            cout << "Found: " << temp->title << " by " << temp->artist << endl;
            return temp;
        }
        temp = temp->next;
    }

    cout << "Song not found\n";
    return nullptr;
}
Playlist* searchPlaylist()   // this function is for searching for a playlist by its name and printing its details if found
{
    string name;
    cout << "Enter playlist name: ";
    getline(cin, name);

    Playlist* temp = headPlaylist;

    while (temp != nullptr)
    {
        if (temp->name == name)
        {
            cout << "Playlist found: " << temp->name << endl;
            return temp;
        }
        temp = temp->next;
    }

    cout << "Playlist not found\n";
    return nullptr;
}
void deleteSong(Playlist* playlist)
{
    if (playlist == nullptr || playlist->headSong == nullptr)
    {
        cout << "Playlist is empty.\n";
        return;
    }

    // ================= STACK / QUEUE =================
    if (mode == 1 || mode == 2)
    {
        Song* temp = playlist->headSong;
        playlist->headSong = temp->next;

        if (mode == 1)
            cout << "Dequeued: " << temp->title << endl;
        else
            cout << "Popped: " << temp->title << endl;

        delete temp;
        playlist->songCount--;
        return;
    }

    // ================= LINKED LIST MODE =================
    string title;
    cout << "Enter song title to delete: ";
    getline(cin, title);

    Song* temp = playlist->headSong;
    Song* prev = nullptr;

    if (temp->title == title)
    {
        playlist->headSong = temp->next;
        delete temp;
        playlist->songCount--;
        cout << "Deleted successfully.\n";
        return;
    }

    while (temp != nullptr && temp->title != title)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr)
    {
        cout << "Song not found.\n";
        return;
    }

    prev->next = temp->next;
    delete temp;
    playlist->songCount--;

    cout << "Deleted successfully.\n";
}
    void deletePlaylist()    // this function is for deleting a playlist by its name 
    {
        string name;
        cout << "Enter playlist name to delete: ";
        getline(cin, name);

        if (headPlaylist == nullptr)
        {
            cout << "No playlists available\n";
            return;
        }

        Playlist* temp = headPlaylist;
        Playlist* prev = nullptr;

        // delete first playlist
        if (temp->name == name)
        {
            headPlaylist = temp->next;

            Song* songTemp = temp->headSong;
            while (songTemp != nullptr)
            {
                Song* toDelete = songTemp;
                songTemp = songTemp->next;
                delete toDelete;
            }

            delete temp;
            cout << "Playlist deleted successfully\n";
            return;
        }

        // search rest
        while (temp != nullptr && temp->name != name)
        {
            prev = temp;
            temp = temp->next;
        }

        if (temp == nullptr)
        {
            cout << "Playlist not found\n";
            return;
        }

        prev->next = temp->next;

        Song* songTemp = temp->headSong;
        while (songTemp != nullptr)
        {
            Song* toDelete = songTemp;
            songTemp = songTemp->next;
            delete toDelete;
        }

        delete temp;
        cout << "Playlist deleted successfully\n";
    }
    bool exists(Playlist * head, string name) {
        while (head != NULL) {
            if (head->name == name)
                return true;
            head = head->next;
        }
        return false;
    }

    void renamePlaylist(Playlist * head, string oldName, string newName) {
        if (exists(head, newName)) {
            cout << "Name already exists.\n";
            return;
        }

        Playlist* temp = head;

        while (temp != NULL) {
            if (temp->name == oldName) {
                temp->name = newName;
                cout << "Renamed successfully.\n";
                return;
            }
            temp = temp->next;
        }

        cout << "Playlist not found.\n";
    }

    void savePlaylists(Playlist * head) {
        ofstream file("playlists.txt"); // open file for writing

        if (!file) {
            cout << "Error opening file.\n";
            return;
        }

        Playlist* temp = head;

        while (temp != NULL) {
            file << temp->name << endl; // write each playlist name
            temp = temp->next;
        }

        file.close(); // close file
        cout << "Playlists saved successfully.\n";
    }
    int main()
    {
        int choice;
        cout << "Create your first playlist.\n";
        createPlaylist();

        string answer;
        string edit;

        do {
            do {

                Playlist* p = nullptr;
                cout << "\n===== SONGS MENU =====\n";
                cout << "1. Add Song\n";
                cout << "2. Insert Song\n";
                cout << "3. Display Songs\n";
                cout << "4. Sort Songs\n";
                cout << "5. Search Song\n";
                cout << "6. Delete Song\n";
                cout << "7. Exit to Playlist Menu\n";


                do {
                    cout << "\n>>Enter choice: ";
                    cin >> choice;
                    cin.ignore();

                    if (choice >= 1 && choice <= 6) {
                        p = selectPlaylist();

                        if (!p) continue;

                        if (choice == 1) {
                            addSong(p);
                        }
                        else if (choice == 2) {
                            insertSong(p);
                        }
                        else if (choice == 3) {
                            displaySongs(p);
                        }
                        else if (choice == 4) {
                            int s;
                            cout << "1. Quick Sort\n";
                            cout << "2. Heap Sort\n";
                            cout << "3. Insertion Sort\n";
                            cin >> s;
                            cin.ignore();

                            if (s == 1)
                                quickSort(p);
                            else if (s == 2)
                                heapSort(p);   // or simpleHeapSort wrapper
                            else
                                insertionSort(p);
                            cout << "Sorted successfully!\n";
                        }
                        else if (choice == 5) {
                            searchSong(p);
                        }
                        else if (choice == 6) {
                            deleteSong(p);
                        }
                    }
                } while (choice != 7);

                cout << "\nDo you want to create another playlist? (yes/no): ";
                getline(cin, answer);

                if (answer == "yes" || answer == "YES") {
                    createPlaylist();
                }

            } while (answer == "yes" || answer == "YES");
            cout << "Do you want to edit a playlist? (yes/no)\n";
            getline(cin, edit);
        } while (edit == "yes" || edit == "Yes");
        // =======================
        // UI 2 ? PLAYLIST MENU
        // =======================
        cout << "\n===== PLAYLIST MENU =====\n";
        cout << "1. Show Playlists\n";
        cout << "2. Search Playlist\n";
        cout << "3. Delete Playlist\n";
        cout << "4. Rename Playlist\n";
        cout << "5. Save Playlists\n";
        cout << "6. Exit\n";
        do {

            cout << "\n>>Enter choice: ";

            cin >> choice;
            cin.ignore();

            if (choice == 1) {
                Playlist* temp = headPlaylist;

                if (temp == nullptr) {
                    cout << "No playlists available\n";
                }
                else {
                    cout << "\nPlaylists:\n";
                    while (temp != nullptr) {
                        cout << "- " << temp->name
                            << " (" << temp->songCount << " songs)\n";
                        temp = temp->next;
                    }
                }
            }
            else if (choice == 2) {
                searchPlaylist();
            }
            else if (choice == 3) {
                deletePlaylist();
            }
            else if (choice == 4) {
                string oldName, newName;
                cout << "Enter old name: ";
                getline(cin, oldName);
                cout << "Enter new name: ";
                getline(cin, newName);
                renamePlaylist(headPlaylist, oldName, newName);
            }
            else if (choice == 5) {
                savePlaylists(headPlaylist);
            }
            else if (choice == 6) {
                cout << "Goodbye!\n";
            }
            else {
                cout << "Invalid choice\n";
            }

        } while (choice != 6);

        return 0;
    }
