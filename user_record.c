 // 

 #include<stdio.h>
 #include<stdlib.h>
 #include<string.h>

 #define DATA_FILE "users_details.dat"
 #define MENU_FILE "menu.cfg"
 #define FIELDS_FILE "fields.cfg"
 #define SIZE_OF_STRING 50
 // #define MAXIMUM_FIELDS 10
 // #define MAXIMUM_LENGTH 50

 FILE *fp_menu, *fp_fields, *fp_user;
 char field_name[SIZE_OF_STRING];
 char field_value[SIZE_OF_STRING];
 int record_number;
 int fields_count = 0;
 int record_size;
 char input_id[SIZE_OF_STRING];
 char fields[SIZE_OF_STRING];
 

 int show_menu();
 // int read_fields();
 int add_user_details();
 int show_all_users_details();
 int update_user_details();
 int delete_user_details();

 int print_result(int);
 int open_fields_file();
 int close_file(FILE*);
 int remove_new_line(char *);
 int get_fields_count();
 int find_user_record_postion(FILE*, char *, int);

 int show_menu()
 {
 	char menu_options[SIZE_OF_STRING];
 	int menu_counter = 1;
 	fp_menu = fopen(MENU_FILE, "r");
 	if (!fp_menu)
 	{
 		printf("Sorry %s not found.\n", MENU_FILE);
 		return 0;
 	}
 	else
 	{
 		printf("\n======= MENU =======\n");
 		while (fgets(menu_options, SIZE_OF_STRING, fp_menu))
 		{
 			remove_new_line(menu_options);
 			printf("%d. %s\n", menu_counter, menu_options);
 			menu_counter++;
 		}
 	}
 	fclose(fp_menu);
 	return 1;
 }

 int add_user_details()
 {
 	fp_user = fopen(DATA_FILE, "a");
 	if (!fp_user)
 	{
 		return 0;
 	}
 		open_fields_file();
 		while (fgets(field_name, SIZE_OF_STRING, fp_fields))
 	{
 		remove_new_line(field_name);
 		printf("Enter %s: \n", field_name);
 		fgets(field_value, SIZE_OF_STRING, stdin);
 		remove_new_line(field_value);
 		fprintf(fp_user, "%s", SIZE_OF_STRING, field_value);
 	}
 	close_file(fp_user);
 	close_file(fp_fields);
 	return 1;
 }




int show_all_users_details()
{
	fp_user = fopen(DATA_FILE, "r");
	if (!fp_user)
	{
		return 0;
	}
	else
	{
		while (fgets(field_value, SIZE_OF_STRING, fp_user))
		{
			printf("%s", SIZE_OF_STRING, field_value);
		}
		close_file(fp_user);
	}
	return 1;
}

int delete_user_details()
{
	
	fields_count = get_fields_count();
	record_size = fields_count * SIZE_OF_STRING;
	printf("Enter User Id to update: ");
	fgets(input_id, SIZE_OF_STRING, stdin);
	remove_new_line(input_id);
	fp_user = fopen(DATA_FILE, "r+");
	if (!fp_user)
	{
		return 0;
	}
	int position = find_user_record_postion(fp_user, input_id, record_size);
	if (position == -1)
	{
		close_file(fp_user);
		return  0;
	}
	fseek(fp_user, position, SEEK_SET);
	for (int fields_counter = 0; fields_counter < fields_count; fields_counter++)
	{
		fprintf(fp_user, "%s\n", SIZE_OF_STRING - 1, " ");
	}
	close_file(fp_user);
	return 1;
}

 int update_user_details()
 {
 	fields_count = get_fields_count();
 	record_size = fields_count * SIZE_OF_STRING;
 	printf("Enter User Id to delete: ");
 	fgets(input_id, SIZE_OF_STRING, stdin);
 	remove_new_line(input_id);
 	fp_user = fopen(DATA_FILE, "r+");
 	if (!fp_user)
 	{
 		return 0;
 	}
 	
 	int position = find_user_record_postion(fp_user, input_id, record_size);
 	if (position == -1)
 	{
 		close_file(fp_user);
 		return 0;
 	}
	fseek(fp_user, position, SEEK_SET);
	open_fields_file();
	while (fgets(field_name, SIZE_OF_STRING, fp_fields))
	{
		remove_new_line(field_name);
		printf("Enter %s: ", field_name);
		fgets(field_value, SIZE_OF_STRING, stdin);
		remove_new_line(field_value);
		fprintf(fp_user, "%s\n", field_value);
	}
	close_file(fp_fields);
	close_file(fp_user);
	 return 1;
 }

 int find_user_record_postion(FILE *fp, char *user_id, int record_size)
 {
 	char temporary_veriable[SIZE_OF_STRING];
 	while (1)
 	{
 		int position = ftell(fp);
 		if (!fgets(temporary_veriable, SIZE_OF_STRING, fp))
 		{
 			return 0;
 		}
 		remove_new_line(temporary_veriable);
 		if(strcmp(temporary_veriable, user_id) == 0)
 		{
 			return position;
 		}
 		fseek(fp, record_size - SIZE_OF_STRING, SEEK_CUR);
 	}
 }

 int get_fields_count()
 {
 	int count = 0;
 	open_fields_file();
 	while (fgets(field_name, SIZE_OF_STRING, fp_fields))
 	{
 		count ++;
 	}
 	close_file(fp_fields);
 	return count;
 }

 int open_fields_file()
 {
 	fp_fields = fopen(FIELDS_FILE, "r");
 	return 1;
 }

 int close_file(FILE *fp)
 {
 	if (fp)
 	{
 		fclose(fp);
 		fp = NULL;
 	}
 	return 1;
 }

 int print_result(int operation_result)
 {
 	printf(operation_result ? "Request processed successfully!\n" : "Failed in processing the request!\n");
 	return 1;
 }

 int remove_new_line(char *str)
 {
 	int counter = 0;
 	while (str[counter] != '\0')
 	{
 		if (str[counter] == '\n' || str[counter] == '\r')
 		{
 			str[counter] = '\0';
 			break;
 		}
 		counter++;
 	}
 	return 1;
 }


 int main()
 {
 	int choice, operation_result;

 	// read_fields(fields, &fields_count);
 	show_menu();
 	do
 	{
 		printf("Enter any option: ");
 		scanf("%d", &choice);
 		getchar();
 		switch (choice)
 		{
 			case 1: operation_result = add_user_details();
 				print_result(operation_result);
 				break;
 			case 2: operation_result = show_all_users_details();
 				print_result(operation_result);
 				break;
 			case 3: operation_result = update_user_details();
 				print_result(operation_result);
 				break;
 			case 4: operation_result = delete_user_details();
 				print_result(operation_result);
 				break;
 			case 5: printf("Exiting...\n");
 				break;
 			default:printf("Invalid choice\n");					
 		}
 	} while (choice != 5);
 	return 0;
 }


