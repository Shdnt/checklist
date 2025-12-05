#include "checklist.h"

int main_01 () {

    vector<task> main_task_list;

    read_from_file(main_task_list);

    //main_task_list.erase(main_task_list.begin());

    view_task_long(main_task_list);

    sort_task(main_task_list);
    cout<<"After sorting"<<endl;

    view_task_long(main_task_list);

    /*cout<<"Adding new task:"<<endl;
    add_task(main_task_list);

    cout<<"After adding task:"<<endl;
    view_task_long(main_task_list);

    getline(cin,wait_for_user);*/

    write_to_file(main_task_list);


    return 0;
}

int main () {
    vector<task> main_task_list;

    read_from_file(main_task_list);

    main_menu(main_task_list);

    return 0;
}