#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <vector>

using namespace std;

#define FALSE 0
#define TRUE 1

char csv_delimiter = ',';
int total_task =0;
string wait_for_user;
string file_name = "checklist.csv";

bool valid_date = TRUE;
bool delete_check = FALSE;
bool edit_check = FALSE;

void date_check (int year_num, int month_num, int date_num) {       //Check if date exist
    valid_date = TRUE;

    //Check if user entered valid value for month and date
    if ( (month_num>12) || (month_num<1) || (date_num>31) || (date_num<1) ) {
        valid_date = FALSE;
        return;
    }

    //If not leap year check if Ferbuary and if date > 28
    if ( (year_num%4 != 0) && (month_num == 2) && (date_num>28)) {
        valid_date = FALSE;
        return;
    }
    if ( (year_num%4 == 0) && (month_num == 2) && (date_num>29)) {
        valid_date = FALSE;
        return;
    }
    
    //Check other 30-day months
    if ( (date_num>30) && ( (month_num == 4) || (month_num == 6) || (month_num == 9) || (month_num == 11) )) {
        valid_date = FALSE;
        return;
    }

}

void trim (string &test_string) {
    test_string = regex_replace(test_string, regex("^ +| +$|( ) +"), "$1");
}

class task
{
    private:
    string name;
    string description;
    int due_date;
    int task_num;

    public:
    task(){}

    task(int d,string a, string b = "Default description", int c=20251224) {
        name = a;
        description = b;
        due_date = c;
        task_num = d;
    }

    task (task &a) {
        name = a.get_name();
        description = a.get_des();
        due_date = a.get_date();
        task_num = a.get_index();
    }

    task (task&&) = default;

    task (const task &a) {      //Copy constructor
        name = a.name;
        description = a.description;
        due_date = a.due_date;
        task_num = a.task_num;
    }

    string get_name () {
        return name;
    }
    string get_des () {
        return description;
    }
    int get_date () {
        return due_date;
    }
    int get_index () {
        return task_num;
    }
    string get_date_text () {
        string buffer;
        buffer = to_string(due_date).substr(0,4) + '/' + to_string(due_date).substr(4,2) + '/' + to_string(due_date).substr(6,2);
        return buffer;
    }

    void set_name ( string a ) {
        name = a;
    }
    void set_des ( string a ) {
        description = a;
    }
    void set_date ( string a ) {
        if ( a == "Due date") {
            due_date = 0;
        } else if ((a.length() == 8) && ((int(a[0])-48)<10) && ((int(a[0])-48)>0)) {
            due_date = stoi(a);
        } else if ((a.length() == 10) && ((int(a[0])-48)<10) && ((int(a[0])-48)>0)) {
            a.erase(4,1);
            a.erase(6,1);
            due_date = stoi(a);
        }
    }
    void set_date ( int a ) {
        due_date = a;
    }
    void set_index ( int a ) {
        task_num = a;
    }

    /*void set_index ( string a ) {
        int first_char = int(a[0])-48;
        if ((first_char<1) || (first_char>9) ) {
            task_num = 0;
        } else {
            task_num = stoi(a);
        }
    }*/

    friend ostream& operator << (ostream& output, task& a) {
        output<<csv_delimiter<<a.get_name()<<csv_delimiter<<a.get_date_text()<<csv_delimiter<< a.get_des();
        return output;
    }
    
    friend istream& operator >> (istream& input, task& a) {
        string buffer;

        cout<<"Please enter task name"<<endl;
        do {
            getline(cin,buffer);
            trim(buffer);
        } while (buffer == "");       
        a.set_name(buffer);
        cout<<endl;

        Due_date_label:
        cout<<"Please enter task due date"<<endl;
        cout<<"Date format is YYYY/MM/DD"<<endl;
        do {
            getline(cin,buffer);
            trim(buffer);
        } while (buffer == "");
        string buffer_02;
        buffer_02 = buffer;

        int first_char = int(buffer_02[0])-48;
        /*String format check*/
        if (buffer.length() == 8) {
            a.set_date(stoi(buffer));
        } else if ( (buffer_02.length() == 10) && (buffer_02[4] == '/') && (buffer_02[7] == '/') && (first_char <10)&& (first_char >1) ) {
            buffer_02.erase(4,1);
            buffer_02.erase(6,1);
            first_char = stoi(buffer_02);
            if (first_char<20000101) {
                cout<<"Error. Please enter a date after 2000/01/01."<<endl;
                goto Due_date_label;
            } else {
                date_check(stoi(buffer.substr(0,4)),stoi(buffer.substr(5,2)),stoi(buffer.substr(8,2)));
                if (valid_date) {
                    a.set_date(buffer);
                } else {
                    cout<<"Error. Please enter a valid date"<<endl;
                    goto Due_date_label;
                }
                
            }
        } else {
            cout<<"Error. Please enter the correct date format."<<endl<<endl;
            goto Due_date_label;
        }
        cout<<endl;

        cout<<"Please enter task description"<<endl;
        do {
            getline(cin,buffer);
            trim(buffer);
        } while (buffer == "");
        a.set_des(buffer);

        return input;
    }

    task & operator=( task & rhs)    {
        if(this == &rhs) {
            return *this;
        }
        name = rhs.get_name();
        task_num = rhs.get_index();
        description = rhs.get_des();
        due_date = rhs.get_date();
        return *this;
    }

};

task task_delete_save;
task task_edit_save;

void main_menu (vector<task> &main_task_list);
void read_from_file (vector<task> &main_task_list);
void write_to_file (vector<task> &main_task_list);

void view_task_long (vector<task> &main_task_list); //Option 7
void view_task_short (vector<task> &main_task_list); //Option 1
void view_task_detail (vector<task> &main_task_list); //Option 6
void add_task (vector<task> &main_task_list); //Option 2
void edit_task (vector<task> &main_task_list, task &task_edit_save); //Option 3
void edit_task_undo (vector<task> &main_task_list, task &task_edit_save); //Option 8
void delete_task (vector<task> &main_task_list, task &task_delete_save); //Option 4
void delete_task_undo (vector<task> &main_task_list, task &task_delete_save); //Option 9
void sort_task (vector<task> &main_task_list); //Option 5

void main_menu (vector<task> &main_task_list) {
    int user_input;

    Main_menu_label:
    if (1) {
        cout<<endl<<"***Main menu***"<<endl;
        cout<<"1. Print task list"<<endl;
        cout<<"2. Add task"<<endl;
        cout<<"3. Edit task"<<endl;
        cout<<"4. Delete task"<<endl;
        cout<<"5. Sort task by due date"<<endl;
        cout<<"6. View single task details"<<endl;
        cout<<"7. View all task detail"<<endl;
        cout<<"8. Undo last task edit"<<endl;
        cout<<"9. Undo last task delete"<<endl;
        cout<<"10. End program and write to file"<<endl;
        cout<<"11. End program without write to file"<<endl;
        cout<<"Enter number from keyboard"<<endl;
    }

    cin>>user_input;

    //Check user input
    if (    (cin.fail())  ||    (user_input>11)  || (user_input<1)  ) {
        cin.clear();
        cout<<endl;
        cout<<"Error. Please choose a valid option."<<endl;
        cin.ignore(1000,'\n');
        goto Main_menu_label;
    }

    //Ignore remaining inputs and clear console screen
    cin.ignore(1000,'\n');
    system("cls");

    switch (user_input) {
        case 1: {       //Print task index,name and due date
            view_task_short (main_task_list);
            cout<<endl<<"Press Enter to return to the main menu"<<endl;
            getline(cin,wait_for_user);
            system("cls");
            goto Main_menu_label;
        }
        case 2: {       //Add task
            add_task (main_task_list);
            cout<<endl<<"***Task added successfully, press Enter to return to Main menu***"<<endl;
            getline(cin,wait_for_user);
            system("cls");
            goto Main_menu_label;
        }
        case 3: {       //Edit task
            edit_task (main_task_list,task_edit_save);
            cout<<endl<<"***Task edit successfully, press Enter to return to Main menu***"<<endl;
            getline(cin,wait_for_user);
            system("cls");
            goto Main_menu_label;
        }
        case 4: {       //Delete task
            delete_task (main_task_list,task_delete_save);
            cout<<endl<<"***Press Enter to return to Main menu***"<<endl;
            getline(cin,wait_for_user);
            system("cls");
            goto Main_menu_label;
        }
        case 5: {       //Sort task by due date
            sort_task (main_task_list);
            cout<<"Sort completed"<<endl;
            cout<<"Press Enter to return to main menu"<<endl;
            getline(cin,wait_for_user);
            system("cls");
            goto Main_menu_label;
        }
        case 6: {       //Print description of 1 task
            view_task_detail(main_task_list);
            cout<<"Press Enter to return to main menu"<<endl;
            getline(cin,wait_for_user);
            system("cls");
            goto Main_menu_label;
        }
        case 7: {       //Print task index, name, due date and description 
            view_task_long(main_task_list);
            cout<<endl<<"Press Enter to return to the main menu"<<endl;
            getline(cin,wait_for_user);
            system("cls");
            goto Main_menu_label;
        }
        case 8: {       //Undo last task edit
            edit_task_undo(main_task_list,task_edit_save);
            cout<<endl<<"Press Enter to return to the main menu"<<endl;
            getline(cin,wait_for_user);
            system("cls");
            goto Main_menu_label;
        }
        case 9: {       //Undo last task delete
            delete_task_undo(main_task_list,task_delete_save);
            
            cout<<endl<<"Press Enter to return to the main menu"<<endl;
            getline(cin,wait_for_user);
            system("cls");
            goto Main_menu_label;
        }
        case 10: {       //End program and write contents to checklist.csv file
            write_to_file(main_task_list);
            cout<<"Write to file completed"<<endl;
            cout<<"Press Enter to end program"<<endl;
            getline(cin,wait_for_user);
            break;
        }
        case 11: {      //End program without writing contents to checklist.csv file
            cout<<"Press Enter to close the program."<<endl;
            getline(cin,wait_for_user);
            break;
        }
    }
}

void read_from_file (vector<task> &main_task_list) {
    
    ifstream in_file;
    string csv_buffer;
    task task_buffer;
    in_file.open(file_name);
    getline(in_file,csv_buffer);        //Ignore the first line in the file aka the header line
    
    Read_file_label:
    getline(in_file,csv_buffer,csv_delimiter);
    if (    ((int(csv_buffer[0])-48)>0) &&  ((int(csv_buffer[0])-48)<10)  ) {
        total_task++;
        task_buffer.set_index(total_task);
        getline(in_file,csv_buffer,csv_delimiter);
        task_buffer.set_name(csv_buffer);
        getline(in_file,csv_buffer,csv_delimiter);
        task_buffer.set_date(csv_buffer);
        getline(in_file,csv_buffer);
        task_buffer.set_des(csv_buffer);
        main_task_list.push_back(task_buffer);
        goto Read_file_label;
    }  

    in_file.close();        //Close the file
    
}

void write_to_file (vector<task> &main_task_list) {
    ofstream out_file;
    out_file.open(file_name);
    out_file<<"Index,Task Name,Due Date,Task Description"<<endl;        //Write header line as the first line
    
    for (int i =0; i<main_task_list.size();i++) {
        out_file<<i+1<<main_task_list[i]<<endl;
    }

    out_file.close();
}

void view_task_long (vector<task> &main_task_list) {        //Print all task's index, name, due date and description
    cout<<"Index,Task Name,Due Date,Task Description"<<endl;
    for (int i=0; i<main_task_list.size();i++) {
        cout<<"----------------------------------------"<<endl;
        cout<<i+1<<main_task_list[i]<<endl;
    }

    cout<<"Total task";
    if ( total_task > 1) {
        cout<<"s";
    }
    cout<<": "<<total_task<<endl;
}

void view_task_short (vector<task> &main_task_list) {       //Print all task's index, name and due date
    cout<<"Index,Task Name,Due Date"<<endl;
    for (int i=0; i<main_task_list.size();i++) {
        cout<<i+1<<csv_delimiter<<main_task_list[i].get_name()<<csv_delimiter<<main_task_list[i].get_date_text()<<endl;
    }

    cout<<"Total task";
    if ( total_task > 1) {
        cout<<"s";
    }
    cout<<": "<<total_task<<endl;
}

void view_task_detail (vector<task> &main_task_list) {
    int task_num;
    View_task_label:
    view_task_short(main_task_list);        //Print all task's index, name and due date
    cout<<"Choose task number to view"<<endl;
    
    //Read, check user's input and ignore remaining input
    cin >> task_num;
    if (    (cin.fail())  ||    (task_num>total_task)  || (task_num<1)  ) {
        cin.clear();
        cout<<endl;
        cout<<"Error. Please choose a valid option."<<endl;
        cin.ignore(1000,'\n');
        goto View_task_label;
    }
    cin.ignore(1000,'\n');
    system("cls");

    //Print selected task's details
    cout<<endl;
    cout<<"Task Name: "<<main_task_list[task_num-1].get_name()<<endl;
    cout<<"Task Due Date: "<<main_task_list[task_num-1].get_date_text()<<endl;
    cout<<"Task Description: "<<main_task_list[task_num-1].get_des()<<endl;
    cout<<endl;
}

void add_task (vector<task> &main_task_list) {
    total_task++;
    task task_buffer;
    cin>>task_buffer;
    task_buffer.set_index(time(0));     //Set index of new task to be the current time
    main_task_list.push_back(task_buffer);
}

void edit_task (vector<task> &main_task_list, task &task_edit_save) {
    string string_buffer;
    int task_edit_num;
    Edit_task_label:
    view_task_short(main_task_list);        //Print all task's index, name and due date
    cout<<"Choose task number to edit"<<endl;
    
    //Read, check user's input and ignore remaining input
    cin >> task_edit_num;
    if (    (cin.fail())  ||    (task_edit_num>total_task)  || (task_edit_num<1)  ) {
        cin.clear();
        cout<<endl;
        cout<<"Error. Please choose a valid option."<<endl;
        cin.ignore(1000,'\n');
        goto Edit_task_label;
    }
    cin.ignore(1000,'\n');
    system("cls");

    //Print selected task's details
    cout<<endl;
    cout<<"Task Name: "<<main_task_list[task_edit_num-1].get_name()<<endl;
    cout<<"Task Due Date: "<<main_task_list[task_edit_num-1].get_date_text()<<endl;
    cout<<"Task Description: "<<main_task_list[task_edit_num-1].get_des()<<endl;
    cout<<endl;
    task_edit_save = main_task_list[task_edit_num-1];       //Save task's details before editing

    cout<<"Enter new task name:"<<endl;
    getline(cin,string_buffer);
    main_task_list[task_edit_num-1].set_name(string_buffer);
    cout<<"Enter new task due date, date format YYYY/MM/DD:"<<endl;
    
    Due_date_label:
    cout<<"Date format is YYYY/MM/DD"<<endl;
    do {
        getline(cin,string_buffer);
        trim(string_buffer);
    } while (string_buffer == "");
    string buffer_02;
    buffer_02 = string_buffer;

    int first_char = int(buffer_02[0])-48;
    /*String format check*/
    if (string_buffer.length() == 8) {
        main_task_list[task_edit_num-1].set_date(string_buffer);
    } else if ( (buffer_02.length() == 10) && (buffer_02[4] == '/') && (buffer_02[7] == '/') && (first_char <10)&& (first_char >1) ) {
        buffer_02.erase(4,1);
        buffer_02.erase(6,1);
        first_char = stoi(buffer_02);
        if (first_char<20000101) {
            cout<<"Error. Please enter a date after 2000/01/01."<<endl;
            goto Due_date_label;
        } else {
            date_check(stoi(string_buffer.substr(0,4)),stoi(string_buffer.substr(5,2)),stoi(string_buffer.substr(8,2)));
            if (valid_date) {
                main_task_list[task_edit_num-1].set_date(string_buffer);
            } else {
                cout<<"Error. Please enter a valid date"<<endl;
                goto Due_date_label;
            }
                
        }
    } else {
        cout<<"Error. Please enter the correct date format."<<endl<<endl;
        goto Due_date_label;
    }

    cout<<"Enter new task description:"<<endl;
    getline(cin,string_buffer);
    main_task_list[task_edit_num-1].set_des(string_buffer);
    edit_check = TRUE;      //Set edit_check flag to TRUE to enable Undo last task edit option in Main Menu
}

void edit_task_undo (vector<task> &main_task_list, task &task_edit_save) {
    if (edit_check) {
        for (int i =0; i<main_task_list.size();i++) {
            if ( main_task_list[i].get_index() == task_edit_save.get_index() ) {
                main_task_list[i] = task_edit_save;
                cout<<"Undo complete"<<endl;
                edit_check = FALSE;
                break;
            }
        }
        if (edit_check == TRUE) {
            cout<<"The last edited task has been deleted. Please undo delete before attempt to undo edit"<<endl;
        }
    } else {
        cout<<"No task edit have been made yet"<<endl;
    }
}

void delete_task (vector<task> &main_task_list, task &task_delete_save) {
    int task_delete_num;
    string string_buffer;
    //int task_delete_num;
    Delete_task_label:
    view_task_short(main_task_list);        //Print all task's index, name and due date
    cout<<"Choose task number to delete, enter 0 to cancel"<<endl;
    
    //Read, check user's input and ignore remaining input
    cin >> task_delete_num;
    if (    (cin.fail())  ||    (task_delete_num>total_task)  || (task_delete_num<0)  ) {
        cin.clear();
        cout<<endl;
        cout<<"Error. Please choose a valid option."<<endl;
        cin.ignore(1000,'\n');
        goto Delete_task_label;
    }
    cin.ignore(1000,'\n');
    system("cls");

    if ( task_delete_num > 0 ) {
        cout<<endl;
        cout<<"Task Name: "<<main_task_list[task_delete_num-1].get_name()<<endl;
        cout<<"Task Due Date: "<<main_task_list[task_delete_num-1].get_date_text()<<endl;
        cout<<"Task Description: "<<main_task_list[task_delete_num-1].get_des()<<endl;
        cout<<endl;

        cout<<"Press Enter to delete this task, you can undo this action in Main Menu"<<endl;
        getline(cin,wait_for_user);

        task_delete_save = main_task_list[task_delete_num-1];
        delete_check = TRUE;        //Set delete_check flag to TRUE to enable Undo last task delete option in Main Menu
        total_task--;

        for (int i = task_delete_num-1; i<total_task; i++) {
            main_task_list[i] = main_task_list[i+1];
        }
        main_task_list.pop_back();

        cout<<"***Task number ";
        cout<<task_delete_num<<" deleted***"<<endl;

    } else {
        cout<<"***Canceled***"<<endl;
    }
}

void delete_task_undo (vector<task> &main_task_list, task &task_delete_save) {
    if (delete_check == TRUE) {
        main_task_list.push_back(task_delete_save);
        delete_check = FALSE;
        total_task++;
        cout<<"Undo complete"<<endl;
    } else {
        cout<<"No task delete have been made"<<endl;
    }
    
}

void sort_task (vector<task> &main_task_list) {
    task task_buffer;
    for (int i=0; i<main_task_list.size();i++) {
        for (int j =i; j<main_task_list.size();j++) {
            if ( main_task_list[i].get_date() > main_task_list[j].get_date() ) {
                task_buffer = main_task_list[i];
                main_task_list[i] = main_task_list[j];
                main_task_list[j] = task_buffer;
            }
        }
    }

}
