#include <iostream>
#include <string>
#include <cctype>
#include <vector>

using namespace std;

class Task {
public:
    string name;
    int time;
    int priority;
    bool completed;
    char type;

    Task() : name(""), time(0), priority(0), completed(false), type('W') {}
    Task(const string &n, int t, int d, char typ = 'W', bool c = false)
        : name(n), time(t), priority(d), type(typ), completed(c) {}

    void displayTask() const {
        cout << "Name: " << name
             << " | Type: " << (type == 'W' ? "Work" : (type == 'P' ? "Personal" : "Break"))
             << " | Duration: " << time << "m"
             << " | Priority: " << priority
             << " | Completed: " << (completed ? "Yes" : "No")
             << endl;
    }

    void displayPriority() const {
        cout << "Name: " << name
             << " | Type: " << (type == 'W' ? "Work" : (type == 'P' ? "Personal" : "Break"))
             << " | Duration: " << time << "m"
             << " | Priority: " << priority
             << endl;
    }
};

class Stack {
    static const int MAX = 400;
    Task arr[MAX];
    int top;
public:
    Stack() : top(-1) {}
    bool isEmpty() const { return top == -1; }
    bool isFull() const { return top == MAX - 1; }
    void push(const Task &t) {
        if (isFull()) {
            cout << "Stack Overflow\n";
            return;
        }
        arr[++top] = t;
    }
    Task pop() {
        if (isEmpty()) {
            cout << "Stack Underflow\n";
            return Task();
        }
        return arr[top--];
    }
    Task peek() const {
        if (isEmpty()) {
            cout << "Stack Empty\n";
            return Task();
        }
        return arr[top];
    }
    void clear() { top = -1; }
};

class Queue {
    static const int MAX = 400;
    Task arr[MAX];
    int front, rear;
public:
    Queue() : front(-1), rear(-1) {}
    bool isEmpty() const { return front == -1; }
    bool isFull() const { return (rear + 1) % MAX == front; }

    void enqueue(const Task &t) {
        if (isFull()) {
            cout << "Queue Full\n";
            return;
        }
        if (front == -1) front = 0;
        rear = (rear + 1) % MAX;
        arr[rear] = t;
    }

    bool dequeue(Task &out) {
        if (isEmpty()) {
            return false;
        }
        out = arr[front];
        if (front == rear) {
            front = rear = -1;
        } else {
            front = (front + 1) % MAX;
        }
        return true;
    }

    bool getFront(Task &out) const {
        if (isEmpty()) return false;
        out = arr[front];
        return true;
    }

    bool getRear(Task &out) const {
        if (isEmpty()) return false;
        out = arr[rear];
        return true;
    }
    
    bool getHighestPriorityTask(Task &out) const {
        if (isEmpty()) return false;
        
        int minpriority = INT_MAX;
        int minIndex = -1;
        
        for (int i = front; ; i = (i + 1) % MAX) {
            if (arr[i].priority < minpriority) {
                minpriority = arr[i].priority;
                minIndex = i;
            }
            if (i == rear) break;
        }
        
        if (minIndex != -1) {
            out = arr[minIndex];
            return true;
        }
        return false;
    }
    
    bool getLowestPriorityTask(Task &out) const {
        if (isEmpty()) return false;
        
        int maxpriority = -1;
        int maxIndex = -1;
        
        for (int i = front; ; i = (i + 1) % MAX) {
            if (arr[i].priority > maxpriority) {
                maxpriority = arr[i].priority;
                maxIndex = i;
            }
            if (i == rear) break;
        }
        
        if (maxIndex != -1) {
            out = arr[maxIndex];
            return true;
        }
        return false;
    }
    
    int getSize() const {
        if (isEmpty()) return 0;
        if (rear >= front) return rear - front + 1;
        return MAX - front + rear + 1;
    }
    
    void displayAll() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        
        cout << "\nTasks List (" << getSize() << "):\n";
        int count = 1;
        for (int i = front; ; i = (i + 1) % MAX) {
            cout << count++ << ". " << arr[i].name << " [Priority: " << arr[i].priority << "]\n";
            if (i == rear) break;
        }
    }
    
    void displayAllDetailed() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        
        cout << "\nDetailed List (" << getSize() << " tasks):\n";
        int count = 1;
        for (int i = front; ; i = (i + 1) % MAX) {
            cout << count++ << ". ";
            arr[i].displayTask();
            if (i == rear) break;
        }
    }
};

struct LLNode {
    Task t;
    LLNode* next;
    LLNode(const Task &task) : t(task), next(nullptr) {}
};

class LinkedList {
    LLNode* head;
    int completedTasks;
    int totalBreakTime;
    int BurnOutPreventionCount;
    int consecutiveTasksWithoutBreak;
    int workTasksCompleted;
    int personalTasksCompleted;
    char scheduleType;

public:
    LinkedList() : head(nullptr), completedTasks(0), totalBreakTime(0), 
                   BurnOutPreventionCount(0), consecutiveTasksWithoutBreak(0),
                   workTasksCompleted(0), personalTasksCompleted(0), scheduleType('C') {}
    
    void setScheduleType(char type) { scheduleType = type; }
    char getScheduleType() const { return scheduleType; }

    bool isEmpty() const { return head == nullptr; }

    int getCompletedTasks() const { return completedTasks; }
    int getTotalBreakTime() const { return totalBreakTime; }
    int getBurnoutPreventionCount() const { return BurnOutPreventionCount; }
    int getWorkTasksCompleted() const { return workTasksCompleted; }
    int getPersonalTasksCompleted() const { return personalTasksCompleted; }
    int getConsecutiveTasksWithoutBreak() const { return consecutiveTasksWithoutBreak; }

    void recordBreakTime(const Task &t) {
        totalBreakTime += t.time;
        BurnOutPreventionCount++;
        consecutiveTasksWithoutBreak = 0;
    }

    int productivityScore() const {
        int personalScore = personalTasksCompleted * 10;
        int workScore = workTasksCompleted * 5;
        int breakScore = totalBreakTime / 5;
        return personalScore + workScore + breakScore;
    }

    void addActivity(const Task &task) {
        LLNode* n = new LLNode(task);
        if (!head) {
            head = n;
        } else {
            LLNode* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = n;
        }
        if (task.completed) {
            completedTasks++;
            if (task.type == 'W') workTasksCompleted++;
            else if (task.type == 'P') personalTasksCompleted++;
            
            if (task.type != 'B') {
                consecutiveTasksWithoutBreak++;
            }
        }
    }

    void linkedListToStack(Stack &done, Stack &undone) const {
        done.clear();
        undone.clear();
        LLNode* temp = head;
        while (temp) {
            if (temp->t.type == 'W') {
                if (temp->t.completed) done.push(temp->t);
                else undone.push(temp->t);
            }
            temp = temp->next;
        }
    }

    void syncAllTasksTo(LinkedList &otherList) const {
        LLNode* temp = head;
        while (temp) {
            LLNode* otherTemp = otherList.head;
            while (otherTemp) {
                if (otherTemp->t.name == temp->t.name && 
                    otherTemp->t.type == temp->t.type &&
                    otherTemp->t.completed != temp->t.completed) {
                    otherTemp->t.completed = temp->t.completed;
                    
                    if (temp->t.completed) {
                        otherList.completedTasks++;
                        if (temp->t.type == 'W') otherList.workTasksCompleted++;
                        else if (temp->t.type == 'P') otherList.personalTasksCompleted++;
                    } else {
                        if (otherList.completedTasks > 0) otherList.completedTasks--;
                        if (temp->t.type == 'W' && otherList.workTasksCompleted > 0) otherList.workTasksCompleted--;
                        else if (temp->t.type == 'P' && otherList.personalTasksCompleted > 0) otherList.personalTasksCompleted--;
                    }
                    break;
                }
                otherTemp = otherTemp->next;
            }
            temp = temp->next;
        }
    }

    void syncAllTasksFrom(const LinkedList &otherList) {
        LLNode* temp = head;
        while (temp) {
            LLNode* otherTemp = otherList.head;
            while (otherTemp) {
                if (otherTemp->t.name == temp->t.name && 
                    otherTemp->t.type == temp->t.type &&
                    otherTemp->t.completed != temp->t.completed) {
                    
                    bool wasCompleted = temp->t.completed;
                    temp->t.completed = otherTemp->t.completed;
                    
                    if (!wasCompleted && temp->t.completed) {
                        completedTasks++;
                        if (temp->t.type == 'W') workTasksCompleted++;
                        else if (temp->t.type == 'P') personalTasksCompleted++;
                    } else if (wasCompleted && !temp->t.completed) {
                        if (completedTasks > 0) completedTasks--;
                        if (temp->t.type == 'W' && workTasksCompleted > 0) workTasksCompleted--;
                        else if (temp->t.type == 'P' && personalTasksCompleted > 0) personalTasksCompleted--;
                    }
                    break;
                }
                otherTemp = otherTemp->next;
            }
            temp = temp->next;
        }
    }

    void display() const {
        if (!head) {
            cout << "No activities scheduled.\n";
            return;
        }
        LLNode* temp = head;
        int idx = 1;
        int cumulativeTime = 0;
        cout << "\n________________________________________\n";
        cout << "        " << getScheduleTypeName() << " SCHEDULE\n";
        cout << "========================================\n";
        while (temp) {
            int startHour = cumulativeTime / 60;
            int startMin = cumulativeTime % 60;
            cout << " " << idx << ". ";
            printf("[%02d:%02d] ", startHour, startMin);
            temp->t.displayTask();
            cumulativeTime += temp->t.time;
            temp = temp->next;
            idx++;
        }
        cout << "________________________________________\n";
        int totalHours = cumulativeTime / 60;
        int totalMins = cumulativeTime % 60;
        cout << "Total Scheduled Time: " << totalHours << "h " << totalMins << "m\n";
        
        int totalTasks = 0;
        int completed = 0;
        temp = head;
        while (temp) {
            if (temp->t.type != 'B') {
                totalTasks++;
                if (temp->t.completed) completed++;
            }
            temp = temp->next;
        }
        if (totalTasks > 0) {
            cout << "Completion: " << completed << "/" << totalTasks << " tasks (" 
                 << (completed * 100 / totalTasks) << "%)\n";
        }
        cout << "________________________________________\n";
    }
    
    string getScheduleTypeName() const {
        switch(scheduleType) {
            case 'W': return "WORK";
            case 'P': return "PERSONAL";
            case 'C': return "COMBINED";
            default: return "UNKNOWN";
        }
    }

    int size() const {
        int cnt = 0;
        LLNode* temp = head;
        while (temp) { cnt++; temp = temp->next; }
        return cnt;
    }

    int markTaskCompletedByIndex(int idx) {
        if (!head || idx <= 0) return 0;
        int cnt = 1;
        LLNode* temp = head;
        while (temp) {
            if (cnt == idx) {
                if (temp->t.completed) return 0;
                temp->t.completed = true;
                if (isBreakTask(temp->t)) {
                    recordBreakTime(temp->t);
                    return 2;
                } else {
                    completedTasks++;
                    if (temp->t.type == 'W') workTasksCompleted++;
                    else if (temp->t.type == 'P') personalTasksCompleted++;
                    
                    consecutiveTasksWithoutBreak++;
                    return 1;
                }
            }
            temp = temp->next;
            cnt++;
        }
        return 0;
    }

    bool setTaskCompletionByName(const string &name, bool completed) {
        LLNode* temp = head;
        while (temp) {
            if (temp->t.name == name && temp->t.completed != completed) {
                bool wasCompleted = temp->t.completed;
                temp->t.completed = completed;
                
                if (completed && !wasCompleted) {
                    this->completedTasks++;
                    if (temp->t.type == 'W') workTasksCompleted++;
                    else if (temp->t.type == 'P') personalTasksCompleted++;
                } else if (!completed && wasCompleted) {
                    if (this->completedTasks > 0) this->completedTasks--;
                    if (temp->t.type == 'W' && workTasksCompleted > 0) workTasksCompleted--;
                    else if (temp->t.type == 'P' && personalTasksCompleted > 0) personalTasksCompleted--;
                }
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    static bool isBreakTask(const Task &t) {
        return t.type == 'B';
    }

    void displaySummary() const {
        cout << "\n________________________________________\n";
        cout << "   " << getScheduleTypeName() << " PRODUCTIVITY SUMMARY\n";
        cout << "========================================\n";
        cout << "Overall Score: " << productivityScore() << "\n";
        cout << "Work Tasks Completed: " << workTasksCompleted << "\n";
        cout << "Personal Tasks Completed: " << personalTasksCompleted << "\n";
        cout << "Total Break Time: " << totalBreakTime << " minutes\n";
        cout << "Burnout Prevention Breaks: " << BurnOutPreventionCount << "\n";
        cout << "Consecutive Tasks Without Break: " << consecutiveTasksWithoutBreak << "\n";
        
        if (consecutiveTasksWithoutBreak >= 4) {
            cout << "\nWARNING: CRITICAL BURNOUT RISK! Immediate break required!\n";
        } else if (consecutiveTasksWithoutBreak >= 3) {
            cout << "\nWARNING: HIGH BURNOUT RISK! Please schedule a break!\n";
        } else if (consecutiveTasksWithoutBreak >= 2) {
            cout << "\nWARNING: MODERATE BURNOUT RISK! Consider taking a break soon.\n";
        }
        
        if (BurnOutPreventionCount >= 3 && consecutiveTasksWithoutBreak <= 2) {
            cout << "\nEXCELLENT work-life balance!\n";
        } else if (BurnOutPreventionCount >= 2) {
            cout << "\nGood productivity with adequate breaks\n";
        } else {
            cout << "\nKeep going! Remember to take breaks.\n";
        }
        cout << "________________________________________\n";
    }
    
    Task* getTaskAtIndex(int idx) {
        if (idx <= 0) return nullptr;
        LLNode* temp = head;
        int cnt = 1;
        while (temp) {
            if (cnt == idx) return &temp->t;
            temp = temp->next;
            cnt++;
        }
        return nullptr;
    }

    vector<Task> getCompletedWorkTasks() const {
        vector<Task> completedList;
        LLNode* temp = head;
        while (temp) {
            if (temp->t.completed && temp->t.type == 'W') {
                completedList.push_back(temp->t);
            }
            temp = temp->next;
        }
        return completedList;
    }

    vector<Task> getPendingWorkTasks() const {
        vector<Task> pendingList;
        LLNode* temp = head;
        while (temp) {
            if (!temp->t.completed && temp->t.type == 'W') {
                pendingList.push_back(temp->t);
            }
            temp = temp->next;
        }
        return pendingList;
    }

    void clear() {
        LLNode* cur = head;
        while (cur) {
            LLNode* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
        head = nullptr;
        completedTasks = 0;
        totalBreakTime = 0;
        BurnOutPreventionCount = 0;
        consecutiveTasksWithoutBreak = 0;
        workTasksCompleted = 0;
        personalTasksCompleted = 0;
    }

    ~LinkedList() { clear(); }
};

struct TreeNode {
    Task t;
    TreeNode* left;
    TreeNode* right;
    TreeNode(const Task &task) : t(task), left(nullptr), right(nullptr) {}
};

class BurnoutTree {
    TreeNode* root;
    int workingTime;
    Task minPriorityTask;
    Task maxPriorityTask;
    bool hasMinMax;
    char scheduleType;

public:
    BurnoutTree() : root(nullptr), workingTime(0), hasMinMax(false), scheduleType('W') {}

    void setScheduleType(char type) { scheduleType = type; }

    TreeNode* insertNode(TreeNode* node, const Task &task) {
        if (!node) {
            if (!hasMinMax) {
                minPriorityTask = maxPriorityTask = task;
                hasMinMax = true;
            } else {
                if (task.priority < minPriorityTask.priority) minPriorityTask = task;
                if (task.priority > maxPriorityTask.priority) maxPriorityTask = task;
            }
            return new TreeNode(task);
        }
        if (task.priority < node->t.priority) {
            node->left = insertNode(node->left, task);
        } else {
            node->right = insertNode(node->right, task);
        }
        return node;
    }

    void buildTreeFromQueue(Queue &q) {
        clear();
        Task tmp;
        Queue tempQueue = q;
        
        while (tempQueue.dequeue(tmp)) {
            if (tmp.type == scheduleType) {
                root = insertNode(root, tmp);
            }
        }
    }

    void inorderToList(TreeNode* node, LinkedList &ll) {
        if (!node) return;
        inorderToList(node->left, ll);

        ll.addActivity(node->t);
        workingTime += node->t.time;

        int breakDuration = 0;
        if (workingTime > 180) {
            breakDuration = 60;
        } else if (workingTime > 120) {
            breakDuration = 30;
        } else if (workingTime > 60) {
            breakDuration = 15;
        }

        if (breakDuration > 0) {
            Task breakTask("Break", breakDuration, 0, 'B', false);
            ll.addActivity(breakTask);
            workingTime = 0;
        }

        inorderToList(node->right, ll);
    }

    void buildListWithBreaks(LinkedList &ll) {
        workingTime = 0;
        ll.setScheduleType(scheduleType);
        inorderToList(root, ll);
    }

    bool hasPriorityInfo() const { return hasMinMax; }
    Task getMinPriorityTask() const { return minPriorityTask; }
    Task getMaxPriorityTask() const { return maxPriorityTask; }

    void clearNodes(TreeNode* node) {
        if (!node) return;
        clearNodes(node->left);
        clearNodes(node->right);
        delete node;
    }

    void clear() {
        clearNodes(root);
        root = nullptr;
        hasMinMax = false;
    }

    ~BurnoutTree() { clear(); }
};

void getTimeInput(int &hours, int &minutes) {
    while (true) {
        cout << "Enter time (hours minutes, e.g., '2 30' for 2h 30m): ";
        cin >> hours >> minutes;
        if (hours >= 0 && minutes >= 0 && minutes < 60) {
            break;
        }
        cout << "Invalid time! Hours must be >= 0, minutes between 0-59.\n";
    }
}

void displayMarkTaskCompletedMenu(LinkedList &activityList, Stack &doneStack, Stack &undoneStack, 
                                  LinkedList *workList, LinkedList *personalList, LinkedList *combinedList) {
    if (activityList.isEmpty()) {
        cout << "No scheduled activities. Please build this schedule first.\n";
        return;
    }
    
    activityList.display();
    cout << "\nEnter the number of the activity you completed: ";
    int idx; 
    cin >> idx;
    
    int res = activityList.markTaskCompletedByIndex(idx);
    if (res == 0) {
        cout << "Invalid selection or already completed.\n";
    } else if (res == 1 || res == 2) {
        if (res == 1) {
            Task* task = activityList.getTaskAtIndex(idx);
            if (task && task->type == 'W') {
                activityList.linkedListToStack(doneStack, undoneStack);
            }
        }
        
        if (combinedList) {
            if (&activityList == workList) {
                Task* completedTask = activityList.getTaskAtIndex(idx);
                if (completedTask) {
                    combinedList->setTaskCompletionByName(completedTask->name, true);
                    cout << "Task synchronized with combined schedule.\n";
                }
            } else if (&activityList == personalList) {
                Task* completedTask = activityList.getTaskAtIndex(idx);
                if (completedTask) {
                    combinedList->setTaskCompletionByName(completedTask->name, true);
                    cout << "Task synchronized with combined schedule.\n";
                }
            } else if (&activityList == combinedList) {
                Task* completedTask = activityList.getTaskAtIndex(idx);
                if (completedTask) {
                    if (workList) {
                        workList->setTaskCompletionByName(completedTask->name, true);
                    }
                    if (personalList) {
                        personalList->setTaskCompletionByName(completedTask->name, true);
                    }
                    cout << "Task synchronized with work and personal schedules.\n";
                }
            }
        }
        
        if (res == 1) {
            if (activityList.getConsecutiveTasksWithoutBreak() >= 2) {
                cout << "\nBURNOUT ALERT! You've completed " 
                     << activityList.getConsecutiveTasksWithoutBreak() 
                     << " tasks without a break.\n";
            }
            cout << "Excellent! Task marked as completed!\n";
        } else {
            cout << "Great! Break recorded!\n";
        }
    }
}

void displayHeader() {
    cout << "\n";
    cout << "_________________________________________________\n";
    cout << "   PERSONAL PRODUCTIVITY MANAGEMENT SYSTEM\n";
    cout << "=================================================\n";
}

void displayMainMenu() {
    cout << "\n";
    cout << "________________________________________\n";
    cout << "|            MAIN MENU                |\n";
    cout << "========================================\n";
    cout << "| 1. Work Tasks Section (Add)         |\n";
    cout << "| 2. Personal Activities (Add)        |\n";
    cout << "| 3. Build Schedule                   |\n";
    cout << "| 4. Productivity & Summary           |\n";
    cout << "| 5. Mark Tasks as Completed          |\n";
    cout << "| 6. Tasks Status & Priority Tasks    |\n";
    cout << "| 7. Display Schedules                |\n";
    cout << "| 8. Undo/Redo Work Tasks             |\n";
    cout << "| 9. Exit                             |\n";
    cout << "________________________________________\n";
    cout << "Enter your choice: ";
}

void displayWorkMenu() {
    cout << "\n";
    cout << "________________________________________\n";
    cout << "|        WORK TASKS MENU              |\n";
    cout << "========================================\n";
    cout << "| 1. Add Work Tasks                   |\n";
    cout << "| 2. Most and least urgent            |\n";
    cout << "| 3. View Work List (Detailed)        |\n";
    cout << "| 4. Clear Work List                  |\n";
    cout << "| 5. Back to Main Menu                |\n";
    cout << "________________________________________\n";
    cout << "Enter choice: ";
}

void displayPersonalMenu() {
    cout << "\n";
    cout << "________________________________________\n";
    cout << "|     PERSONAL ACTIVITIES MENU        |\n";
    cout << "========================================\n";
    cout << "| 1. Add Personal Tasks               |\n";
    cout << "| 2. Most and least urgent            |\n";
    cout << "| 3. View Personal List (Detailed)    |\n";
    cout << "| 4. Clear Personal List              |\n";
    cout << "| 5. Back to Main Menu                |\n";
    cout << "________________________________________\n";
    cout << "Enter choice: ";
}

void displayScheduleMenu() {
    cout << "\n";
    cout << "________________________________________\n";
    cout << "|       BUILD SCHEDULE MENU           |\n";
    cout << "========================================\n";
    cout << "| 1. Build Work Schedule Only         |\n";
    cout << "| 2. Build Personal Schedule Only     |\n";
    cout << "| 3. Build Combined Schedule          |\n";
    cout << "| 4. Clear All Schedules              |\n";
    cout << "| 5. Back to Main Menu                |\n";
    cout << "________________________________________\n";
    cout << "Enter choice: ";
}

void displaySummaryMenu() {
    cout << "\n";
    cout << "________________________________________\n";
    cout << "|   PRODUCTIVITY & SUMMARY MENU       |\n";
    cout << "========================================\n";
    cout << "| 1. Work Schedule Summary            |\n";
    cout << "| 2. Personal Schedule Summary        |\n";
    cout << "| 3. Combined Schedule Summary        |\n";
    cout << "| 4. Overall Productivity Report      |\n";
    cout << "| 5. Back to Main Menu                |\n";
    cout << "________________________________________\n";
    cout << "Enter choice: ";
}

void displayMarkTasksMenu() {
    cout << "\n";
    cout << "________________________________________\n";
    cout << "|   MARK TASKS COMPLETED MENU         |\n";
    cout << "========================================\n";
    cout << "| 1. Mark Work Schedule Tasks         |\n";
    cout << "| 2. Mark Personal Schedule Tasks     |\n";
    cout << "| 3. Mark Combined Schedule Tasks     |\n";
    cout << "| 4. Back to Main Menu                |\n";
    cout << "________________________________________\n";
    cout << "Enter choice: ";
}

void displaySchedulesMenu() {
    cout << "\n";
    cout << "________________________________________\n";
    cout << "|      DISPLAY SCHEDULES MENU         |\n";
    cout << "========================================\n";
    cout << "| 1. Display Work Schedule            |\n";
    cout << "| 2. Display Personal Schedule        |\n";
    cout << "| 3. Display Combined Schedule        |\n";
    cout << "| 4. Display All Schedules            |\n";
    cout << "| 5. Back to Main Menu                |\n";
    cout << "________________________________________\n";
    cout << "Enter choice: ";
}

void displayUndoRedoMenu() {
    cout << "\n";
    cout << "________________________________________\n";
    cout << "|   UNDO/REDO WORK TASKS MENU         |\n";
    cout << "========================================\n";
    cout << "| Note: Only work tasks can be        |\n";
    cout << "| undone/redone                       |\n";
    cout << "| 1. Undo Last Work Task              |\n";
    cout << "| 2. Redo Last Work Task              |\n";
    cout << "| 3. Show Completed Work Tasks        |\n";
    cout << "| 4. Show Pending Work Tasks          |\n";
    cout << "| 5. Back to Main Menu                |\n";
    cout << "________________________________________\n";
    cout << "Enter choice: ";
}

int main() {
    Queue workQueue, personalQueue;
    Stack doneStack, undoneStack, redoStack;
    BurnoutTree workTree, personalTree;
    LinkedList workActivityList, personalActivityList, combinedActivityList;

    int mainChoice;

    displayHeader();

    do {
        displayMainMenu();

        if (!(cin >> mainChoice)) {
            cin.clear();
            string dummy; cin >> dummy;
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (mainChoice) {
            case 1: {
                int workChoice;
                do {
                    displayWorkMenu();
                    cin >> workChoice;

                    if (workChoice == 1) {
                        cout << "\n________________________________________\n";
                        cout << "          ADD WORK TASKS\n";
                        cout << "========================================\n";
                        
                        int numTasks;
                        cout << "How many work tasks would you like to add? ";
                        cin >> numTasks;
                        
                        for (int i = 0; i < numTasks; i++) {
                            cout << "\n--- Task " << (i + 1) << " of " << numTasks << " ---\n";
                            string name;
                            int hours, minutes, priority;
                            
                            cout << "Enter task name: ";
                            cin.ignore();
                            getline(cin, name);
                            
                            getTimeInput(hours, minutes);
                            int totalMinutes = hours * 60 + minutes;
                            
                            cout << "Enter priority (1=urgent, 10=low priority): ";
                            cin >> priority;
                            if (priority < 1) priority = 1;
                            if (priority > 10) priority = 10;
                            
                            Task t(name, totalMinutes, priority, 'W', false);
                            workQueue.enqueue(t);
                            cout << "Work task added!\n";
                        }
                        cout << "\n" << numTasks << " work tasks added successfully!\n";
                    }
                    else if (workChoice == 2) {
                        cout << "\n________________________________________\n";
                        cout << "           WORK QUEUE\n";
                        cout << "========================================\n";
                        workQueue.displayAll();
                    }
                    else if (workChoice == 3) {
                        cout << "\n________________________________________\n";
                        cout << "       WORK QUEUE (DETAILED)\n";
                        cout << "========================================\n";
                        workQueue.displayAllDetailed();
                    }
                    else if (workChoice == 4) {
                        workQueue = Queue();
                        cout << "\nWork queue cleared.\n";
                    }
                } while (workChoice != 5);
                break;
            }

            case 2: {
                int personalChoice;
                do {
                    displayPersonalMenu();
                    cin >> personalChoice;

                    if (personalChoice == 1) {
                        cout << "\n________________________________________\n";
                        cout << "       ADD PERSONAL TASKS\n";
                        cout << "========================================\n";
                        
                        int numTasks;
                        cout << "How many personal tasks would you like to add? ";
                        cin >> numTasks;
                        
                        for (int i = 0; i < numTasks; i++) {
                            cout << "\n--- Task " << (i + 1) << " of " << numTasks << " ---\n";
                            string name;
                            int hours, minutes, priority;
                            
                            cout << "Enter activity/habit name: ";
                            cin.ignore();
                            getline(cin, name);
                            
                            getTimeInput(hours, minutes);
                            int totalMinutes = hours * 60 + minutes;
                            
                            cout << "Enter priority (1=high, 10=low): ";
                            cin >> priority;
                            if (priority < 1) priority = 1;
                            if (priority > 10) priority = 10;
                            
                            Task t(name, totalMinutes, priority, 'P', false);
                            personalQueue.enqueue(t);
                            cout << "Personal activity added!\n";
                        }
                        cout << "\n" << numTasks << " personal tasks added successfully!\n";
                    }
                    else if (personalChoice == 2) {
                        cout << "\n________________________________________\n";
                        cout << "         PERSONAL QUEUE\n";
                        cout << "========================================\n";
                        personalQueue.displayAll();
                    }
                    else if (personalChoice == 3) {
                        cout << "\n________________________________________\n";
                        cout << "   PERSONAL QUEUE (DETAILED)\n";
                        cout << "========================================\n";
                        personalQueue.displayAllDetailed();
                    }
                    else if (personalChoice == 4) {
                        personalQueue = Queue();
                        cout << "\nPersonal queue cleared.\n";
                    }
                } while (personalChoice != 5);
                break;
            }

            case 3: {
                int scheduleChoice;
                do {
                    displayScheduleMenu();
                    cin >> scheduleChoice;

                    if (scheduleChoice == 1) {
                        if (workQueue.isEmpty()) {
                            cout << "\nWork queue is empty! Add tasks first.\n";
                        } else {
                            cout << "\n________________________________________\n";
                            cout << "     BUILDING WORK SCHEDULE\n";
                            cout << "========================================\n";
                            workActivityList.clear();
                            workTree.setScheduleType('W');
                            workTree.buildTreeFromQueue(workQueue);
                            workTree.buildListWithBreaks(workActivityList);
                            workActivityList.linkedListToStack(doneStack, undoneStack);
                            cout << "\nWork schedule created successfully!\n";
                            cout << "Schedule includes dynamic breaks based on work duration.\n";
                            workActivityList.display();
                        }
                    }
                    else if (scheduleChoice == 2) {
                        if (personalQueue.isEmpty()) {
                            cout << "\nPersonal queue is empty! Add tasks first.\n";
                        } else {
                            cout << "\n________________________________________\n";
                            cout << "   BUILDING PERSONAL SCHEDULE\n";
                            cout << "========================================\n";
                            personalActivityList.clear();
                            personalTree.setScheduleType('P');
                            personalTree.buildTreeFromQueue(personalQueue);
                            personalTree.buildListWithBreaks(personalActivityList);
                            personalActivityList.linkedListToStack(doneStack, undoneStack);
                            cout << "\nPersonal schedule created successfully!\n";
                            personalActivityList.display();
                        }
                    }
                    else if (scheduleChoice == 3) {
                        if (workQueue.isEmpty() && personalQueue.isEmpty()) {
                            cout << "\nBoth queues are empty! Add tasks first.\n";
                        } else {
                            cout << "\n________________________________________\n";
                            cout << "   BUILDING COMBINED SCHEDULE\n";
                            cout << "========================================\n";
                            combinedActivityList.clear();
                            
                            if (!workQueue.isEmpty()) {
                                workTree.setScheduleType('W');
                                workTree.buildTreeFromQueue(workQueue);
                                workTree.buildListWithBreaks(combinedActivityList);
                            }
                            
                            if (!personalQueue.isEmpty()) {
                                personalTree.setScheduleType('P');
                                personalTree.buildTreeFromQueue(personalQueue);
                                personalTree.buildListWithBreaks(combinedActivityList);
                            }
                            
                            combinedActivityList.setScheduleType('C');
                            combinedActivityList.linkedListToStack(doneStack, undoneStack);
                            cout << "\nCombined schedule created successfully!\n";
                            cout << "Work tasks scheduled first, then personal tasks with breaks.\n";
                            combinedActivityList.display();
                        }
                    }
                    else if (scheduleChoice == 4) {
                        workActivityList.clear();
                        personalActivityList.clear();
                        combinedActivityList.clear();
                        doneStack.clear();
                        undoneStack.clear();
                        redoStack.clear();
                        cout << "\nAll schedules and stacks cleared.\n";
                    }
                } while (scheduleChoice != 5);
                break;
            }

            case 4: {
                int summaryChoice;
                do {
                    displaySummaryMenu();
                    cin >> summaryChoice;

                    if (summaryChoice == 1) {
                        if (workActivityList.isEmpty()) {
                            cout << "\nWork schedule not built yet. Build it first.\n";
                        } else {
                            workActivityList.displaySummary();
                        }
                    }
                    else if (summaryChoice == 2) {
                        if (personalActivityList.isEmpty()) {
                            cout << "\nPersonal schedule not built yet. Build it first.\n";
                        } else {
                            personalActivityList.displaySummary();
                        }
                    }
                    else if (summaryChoice == 3) {
                        if (combinedActivityList.isEmpty()) {
                            cout << "\nCombined schedule not built yet. Build it first.\n";
                        } else {
                            combinedActivityList.displaySummary();
                        }
                    }
                    else if (summaryChoice == 4) {
                        cout << "\n________________________________________\n";
                        cout << "     OVERALL PRODUCTIVITY REPORT\n";
                        cout << "========================================\n";
                        int totalWorkCompleted = workActivityList.getWorkTasksCompleted() + 
                                                combinedActivityList.getWorkTasksCompleted();
                        int totalPersonalCompleted = personalActivityList.getPersonalTasksCompleted() + 
                                                   combinedActivityList.getPersonalTasksCompleted();
                        int totalBreaks = workActivityList.getBurnoutPreventionCount() + 
                                         personalActivityList.getBurnoutPreventionCount() + 
                                         combinedActivityList.getBurnoutPreventionCount();
                        
                        cout << " Total Work Tasks Completed: " << totalWorkCompleted << "\n";
                        cout << " Total Personal Tasks Completed: " << totalPersonalCompleted << "\n";
                        cout << " Total Breaks Taken: " << totalBreaks << "\n";
                        cout << "----------------------------------------\n";
                        cout << " Overall Efficiency: ";
                        
                        if (totalBreaks >= 3 && totalWorkCompleted + totalPersonalCompleted >= 5) {
                            cout << "EXCELLENT - Great balance!\n";
                        } else if (totalWorkCompleted + totalPersonalCompleted >= 3) {
                            cout << "GOOD - Productive day!\n";
                        } else {
                            cout << "Keep working - You can do more!\n";
                        }
                        cout << "________________________________________\n";
                    }
                } while (summaryChoice != 5);
                break;
            }

            case 5: {
                int markChoice;
                do {
                    displayMarkTasksMenu();
                    cin >> markChoice;

                    if (markChoice == 1) {
                        cout << "\n________________________________________\n";
                        cout << "   MARK WORK SCHEDULE TASKS\n";
                        cout << "========================================\n";
                        displayMarkTaskCompletedMenu(workActivityList, doneStack, undoneStack, 
                                                    &workActivityList, &personalActivityList, &combinedActivityList);
                    }
                    else if (markChoice == 2) {
                        cout << "\n________________________________________\n";
                        cout << "  MARK PERSONAL SCHEDULE TASKS\n";
                        cout << "========================================\n";
                        displayMarkTaskCompletedMenu(personalActivityList, doneStack, undoneStack,
                                                    &workActivityList, &personalActivityList, &combinedActivityList);
                    }
                    else if (markChoice == 3) {
                        cout << "\n________________________________________\n";
                        cout << "  MARK COMBINED SCHEDULE TASKS\n";
                        cout << "========================================\n";
                        displayMarkTaskCompletedMenu(combinedActivityList, doneStack, undoneStack,
                                                    &workActivityList, &personalActivityList, &combinedActivityList);
                    }
                } while (markChoice != 4);
                break;
            }

            case 6: {
                cout << "\n________________________________________\n";
                cout << "   QUEUE STATUS & PRIORITY TASKS\n";
                cout << "========================================\n";
                
                cout << "\n--- WORK QUEUE ---\n";
                if (!workQueue.isEmpty()) {
                    Task highest, lowest;
                    workQueue.getHighestPriorityTask(highest);
                    workQueue.getLowestPriorityTask(lowest);
                    
                    cout << " Total tasks in queue: " << workQueue.getSize() << "\n";
                    cout << " Highest Priority Task (most urgent):\n  ";
                    highest.displayPriority();
                    cout << " Lowest Priority Task (least urgent):\n  ";
                    lowest.displayPriority();
                } else {
                    cout << " Work queue is empty.\n";
                }
                
                cout << "\n--- PERSONAL QUEUE ---\n";
                if (!personalQueue.isEmpty()) {
                    Task highest, lowest;
                    personalQueue.getHighestPriorityTask(highest);
                    personalQueue.getLowestPriorityTask(lowest);
                    
                    cout << " Total activities in queue: " << personalQueue.getSize() << "\n";
                    cout << " Highest Priority Activity (most important):\n  ";
                    highest.displayPriority();
                    cout << " Lowest Priority Activity (least important):\n  ";
                    lowest.displayPriority();
                } else {
                    cout << " Personal queue is empty.\n";
                }
                
                cout << "\n--- SCHEDULE STATUS ---\n";
                cout << " Work Schedule: " << (workActivityList.isEmpty() ? "Not built" : "Built") << "\n";
                cout << " Personal Schedule: " << (personalActivityList.isEmpty() ? "Not built" : "Built") << "\n";
                cout << " Combined Schedule: " << (combinedActivityList.isEmpty() ? "Not built" : "Built") << "\n";
                
                cout << "________________________________________\n";
                break;
            }

            case 7: {
                int displayChoice;
                do {
                    displaySchedulesMenu();
                    cin >> displayChoice;

                    if (displayChoice == 1) {
                        cout << "\n________________________________________\n";
                        cout << "         WORK SCHEDULE\n";
                        cout << "========================================\n";
                        workActivityList.display();
                    }
                    else if (displayChoice == 2) {
                        cout << "\n________________________________________\n";
                        cout << "       PERSONAL SCHEDULE\n";
                        cout << "========================================\n";
                        personalActivityList.display();
                    }
                    else if (displayChoice == 3) {
                        cout << "\n________________________________________\n";
                        cout << "       COMBINED SCHEDULE\n";
                        cout << "========================================\n";
                        combinedActivityList.display();
                    }
                    else if (displayChoice == 4) {
                        cout << "\n________________________________________\n";
                        cout << "         ALL SCHEDULES\n";
                        cout << "========================================\n";
                        
                        cout << "\n1. WORK SCHEDULE:\n";
                        if (workActivityList.isEmpty()) {
                            cout << "   Not built yet\n";
                        } else {
                            workActivityList.display();
                        }
                        
                        cout << "\n2. PERSONAL SCHEDULE:\n";
                        if (personalActivityList.isEmpty()) {
                            cout << "   Not built yet\n";
                        } else {
                            personalActivityList.display();
                        }
                        
                        cout << "\n3. COMBINED SCHEDULE:\n";
                        if (combinedActivityList.isEmpty()) {
                            cout << "   Not built yet\n";
                        } else {
                            combinedActivityList.display();
                        }
                    }
                } while (displayChoice != 5);
                break;
            }

            case 8: {
                int urChoice;
                do {
                    displayUndoRedoMenu();
                    cin >> urChoice;

                    switch (urChoice) {
                        case 1: {
                            if (doneStack.isEmpty()) {
                                cout << "\nNo work tasks to undo.\n";
                            } else {
                                Task t = doneStack.pop();
                                
                                if (t.type == 'W') {
                                    bool undone = false;
                                    
                                    if (workActivityList.setTaskCompletionByName(t.name, false)) {
                                        undone = true;
                                        cout << "\nUndone work task: " << t.name << endl;
                                    }
                                    
                                    if (combinedActivityList.setTaskCompletionByName(t.name, false)) {
                                        undone = true;
                                    }
                                    
                                    if (undone) {
                                        redoStack.push(t);
                                        
                                        combinedActivityList.syncAllTasksFrom(workActivityList);
                                        
                                        workActivityList.linkedListToStack(doneStack, undoneStack);
                                        
                                        cout << "Task undone and changes synchronized with combined schedule.\n";
                                    } else {
                                        cout << "\nWork task not found in any schedule.\n";
                                    }
                                } else {
                                    cout << "\nOnly work tasks can be undone. This is not a work task.\n";
                                    doneStack.push(t);
                                }
                            }
                            break;
                        }
                        case 2: {
                            if (redoStack.isEmpty()) {
                                cout << "\nNo work tasks to redo.\n";
                            } else {
                                Task t = redoStack.pop();
                                
                                if (t.type == 'W') {
                                    bool redone = false;
                                    
                                    if (workActivityList.setTaskCompletionByName(t.name, true)) {
                                        redone = true;
                                        cout << "\nRedone work task: " << t.name << endl;
                                    }
                                    
                                    if (combinedActivityList.setTaskCompletionByName(t.name, true)) {
                                        redone = true;
                                    }
                                    
                                    if (redone) {
                                        doneStack.push(t);
                                        
                                        combinedActivityList.syncAllTasksFrom(workActivityList);
                                        
                                        workActivityList.linkedListToStack(doneStack, undoneStack);
                                        
                                        cout << "Task redone and changes synchronized with combined schedule.\n";
                                    } else {
                                        cout << "\nWork task not found in any schedule.\n";
                                    }
                                } else {
                                    cout << "\nOnly work tasks can be redone. This is not a work task.\n";
                                    redoStack.push(t);
                                }
                            }
                            break;
                        }
                        case 3: {
                            cout << "\n________________________________________\n";
                            cout << "        COMPLETED WORK TASKS\n";
                            cout << "========================================\n";
                            
                            vector<Task> workCompleted = workActivityList.getCompletedWorkTasks();
                            vector<Task> combinedCompleted = combinedActivityList.getCompletedWorkTasks();
                            
                            vector<Task> allCompleted = workCompleted;
                            for (const auto& task : combinedCompleted) {
                                bool found = false;
                                for (const auto& existing : allCompleted) {
                                    if (existing.name == task.name) {
                                        found = true;
                                        break;
                                    }
                                }
                                if (!found) {
                                    allCompleted.push_back(task);
                                }
                            }
                            
                            if (allCompleted.empty()) {
                                cout << " No completed work tasks.\n";
                            } else {
                                cout << " Total Completed Work Tasks: " << allCompleted.size() << "\n\n";
                                for (size_t i = 0; i < allCompleted.size(); i++) {
                                    cout << i+1 << ". ";
                                    allCompleted[i].displayTask();
                                }
                            }
                            break;
                        }
                        case 4: {
                            cout << "\n________________________________________\n";
                            cout << "         PENDING WORK TASKS\n";
                            cout << "========================================\n";
                            
                            vector<Task> workPending = workActivityList.getPendingWorkTasks();
                            vector<Task> combinedPending = combinedActivityList.getPendingWorkTasks();
                            
                            vector<Task> allPending = workPending;
                            for (const auto& task : combinedPending) {
                                bool found = false;
                                for (const auto& existing : allPending) {
                                    if (existing.name == task.name) {
                                        found = true;
                                        break;
                                    }
                                }
                                if (!found) {
                                    allPending.push_back(task);
                                }
                            }
                            
                            if (allPending.empty()) {
                                cout << " No pending work tasks.\n";
                            } else {
                                cout << " Total Pending Work Tasks: " << allPending.size() << "\n\n";
                                for (size_t i = 0; i < allPending.size(); i++) {
                                    cout << i+1 << ". ";
                                    allPending[i].displayTask();
                                }
                            }
                            break;
                        }
                        default:
                            if (urChoice != 5) cout << "\nInvalid choice!\n";
                    }
                } while (urChoice != 5);
                break;
            }

            case 9:
                cout << "\n________________________________________\n";
                cout << "  Thank you for using the Productivity\n";
                cout << "      Management System!\n";
                cout << "________________________________________\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
                break;
        }

    } while (mainChoice != 9);

    return 0;
}