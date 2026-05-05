#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Structure to store fixed details
struct Drama {
    string title;
    string genre;
    float rating;
    string description;
};

// Node for Linked List
struct Node {
    int index;
    Node* next;
    Node(int idx) : index(idx), next(nullptr) {}
};

const int MAX_DRAMAS = 25;
Drama database[MAX_DRAMAS];
Node* genreHead[5] = {nullptr};
int dramaCount = 0;

void addToLinkedList(int dramaIndex, string genre) {
    int listIndex = -1;
    if (genre == "Romance") listIndex = 0;
    else if (genre == "Thriller") listIndex = 1;
    else if (genre == "Fantasy") listIndex = 2;
    else if (genre == "Comedy") listIndex = 3;
    else if (genre == "Action") listIndex = 4;

    if (listIndex == -1) return;

    Node* newNode = new Node(dramaIndex);
    if (genreHead[listIndex] == nullptr) {
        genreHead[listIndex] = newNode;
    } else {
        Node* temp = genreHead[listIndex];
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void initializeData() {
    // Romance
    database[dramaCount++] = {"Crash Landing on You", "Romance", 9.5, 
        "A wealthy heir crash lands in North Korea & falls for an army officer."};
    database[dramaCount++] = {"Goblin", "Romance", 9.4, 
        "An immortal goblin needs a human bride to end his eternal life."};
    database[dramaCount++] = {"What's Wrong with Secretary Kim", "Romance", 9.2, 
        "A perfect secretary decides to quit, making her boss realize his feelings."};
    database[dramaCount++] = {"Business Proposal", "Romance", 9.0, 
        "A blind date turns into a contractual relationship between coworkers."};
    database[dramaCount++] = {"Our Beloved Summer", "Romance", 8.9, 
        "Ex-lovers reunite 5 years later to re-shoot their old documentary."};

    // Thriller
    database[dramaCount++] = {"Squid Game", "Thriller", 9.3, 
        "Hundreds of cash-strapped players fight in deadly children's games."};
    database[dramaCount++] = {"Signal", "Thriller", 9.6, 
        "Detectives communicate across time to solve cold cases."};
    database[dramaCount++] = {"Stranger", "Thriller", 9.4, 
        "A prosecutor without emotions teams up with a warm-hearted detective."};
    database[dramaCount++] = {"Flower of Evil", "Thriller", 9.3, 
        "A man hides his cruel past while his detective wife hunts his identity."};
    database[dramaCount++] = {"Mouse", "Thriller", 9.1, 
        "Story about psychopaths and a predator vs prey game changing lives."};

    // Fantasy
    database[dramaCount++] = {"Alchemy of Souls", "Fantasy", 9.2, 
        "Mages swap souls using magic in a fictional nation called Daeho."};
    database[dramaCount++] = {"Tale of the Nine Tailed", "Fantasy", 8.8, 
        "A 1000-year-old gumiho (fox) falls in love with a tough producer."};
    database[dramaCount++] = {"Hotel Del Luna", "Fantasy", 9.0, 
        "A hotel for ghosts run by a woman cursed for her past sins."};
    database[dramaCount++] = {"The King: Eternal Monarch", "Fantasy", 8.7, 
        "A Korean emperor crosses into a parallel world to close the door."};
    database[dramaCount++] = {"Bring It On, Ghost", "Fantasy", 8.5, 
        "A college student who sees ghosts teams up with an exorcist."};

    // Comedy
    database[dramaCount++] = {"Strong Woman Do Bong Soon", "Comedy", 9.1, 
        "A woman born with superhuman strength becomes a bodyguard."};
    database[dramaCount++] = {"Weightlifting Fairy Kim Bok Joo", "Comedy", 8.9, 
        "Sweet story of athletes growing up and falling in love."};
    database[dramaCount++] = {"Fight For My Way", "Comedy", 9.0, 
        "Childhood friends chase their dreams and realize their love for each other."};
    database[dramaCount++] = {"Hometown Cha-Cha-Cha", "Comedy", 9.2, 
        "A big-city dentist opens a clinic in a seaside village & clashes with the jack-of-all-trades."};
    database[dramaCount++] = {"It's Okay to Not Be Okay", "Comedy", 9.3, 
        "A mental health caregiver and a fairy tale writer heal emotional wounds together."};

    // === ACTION GENRE (UPDATED) ===
    database[dramaCount++] = {"Bloodhounds", "Action", 9.2, 
        "Two young boxers enter the world of private loans and fight against a ruthless loan shark."};
    database[dramaCount++] = {"Taxi Driver", "Action", 9.4, 
        "A mysterious taxi company avenges victims who the law failed to punish."};
    database[dramaCount++] = {"Weak Hero Class 1", "Action", 9.5, 
        "A model student who looks weak uses brains and strategy to fight off violence and bullies."};
    database[dramaCount++] = {"Vigilante", "Action", 8.9, 
        "A police student becomes a vigilante at night to punish criminals who escaped justice."};
    database[dramaCount++] = {"Sweet Home", "Action", 9.0, 
        "A loner boy and his neighbors fight monsters that appear based on human desires."};

    // Map data to Linked Lists
    for (int i = 0; i < dramaCount; i++) {
        addToLinkedList(i, database[i].genre);
    }
}

void sortByRating(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (database[arr[j]].rating < database[arr[j + 1]].rating) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void showRecommendations(string choice) {
    int listIndex = -1;
    if (choice == "Romance") listIndex = 0;
    else if (choice == "Thriller") listIndex = 1;
    else if (choice == "Fantasy") listIndex = 2;
    else if (choice == "Comedy") listIndex = 3;
    else if (choice == "Action") listIndex = 4;

    if (listIndex == -1) {
        cout << "❌ Genre not found in database!\n";
        return;
    }

    int tempIndices[10];
    int count = 0;
    Node* current = genreHead[listIndex];

    while (current != nullptr && count < 10) {
        tempIndices[count++] = current->index;
        current = current->next;
    }

    sortByRating(tempIndices, count);

    cout << "\n🎬 TOP 5 " << choice << " KDRAMAS 🎬\n";
    cout << "----------------------------------------\n";
    int limit = (count < 5) ? count : 5;
    for (int i = 0; i < limit; i++) {
        Drama d = database[tempIndices[i]];
        cout << i + 1 << ". " << setw(25) << left << d.title 
             << " | ⭐ " << d.rating << endl;
        cout << "   " << d.description << endl;
        cout << endl;
    }
    cout << "----------------------------------------\n";
}

int main() {
    initializeData();
    string genreChoice;
    
    cout << "========================================\n";
    cout << "       📺 KDRAMA RECOMMENDER 📺        \n";
    cout << "========================================\n";
    cout << "Available Genres:\n- Romance\n- Thriller\n- Fantasy\n- Comedy\n- Action\n";
    cout << "\nEnter your preferred Genre: ";
    getline(cin, genreChoice);

    showRecommendations(genreChoice);

    return 0;
}
