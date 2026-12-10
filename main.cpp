#include<iostream>
#include<string>
#include<fstream>
#include<conio.h>
#include<stdlib.h>
#include<windows.h>
using namespace std;

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

using namespace std;
//R is a line counter and fle creates a Me.txt file
fstream fle("Me.txt");
int R = 1;

//Used for entering a data in a line
void apnd(string k)
{
	fle.open("Me.txt", ios::app);
	fle << R << ". " << k << endl;
	R++;
	fle.close();
}

//used for a check,explained in VN
void IE()
{
	fle.open("Me.txt", ios::in);
	string s;
	while (getline(fle, s))
		fle >> R;
	fle.close();
}

//used for the return of 1st entry,can be modified to return a specific value
string out()
{

	fle.open("Me.txt", ios::in);
	string s;
	getline(fle, s);
	fle.close();
	return s;
}

//used for the last line return,can be modified to show all records
void dp()
{
	fle.open("Me.txt", ios::in);
	int k;
	string x;
	while (getline(fle, x))
	{
		fle >> x;
	}
	cout << x;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class main_screen
{
public:

	void user_interface();
	void Add_account();
	void Login();
	void admin_panel();
	void user_panel(string username, string pass);
	void user_login();
	void gotoxy(int x, int y);
	void load();
	bool name_validator(string user);
	bool pin_validator(string pass);
	bool email_id_validator(string id);
	bool phone_validator(string phone);
};

struct user
{
	string email_id, name, phone, password;
	char email[30], nam[20], ph[11], pass[4];
	user *next;
};
user *U[26];
//user *head[26], *tail[26];
char temp_charuser[20];
char temp_pass[4];
char temp_id[30];
char temp_ph[11];
string user_name;
bool isempty = true;

class main_class
{
public:
	//friend main_screen;
	main_screen M;
	user encrypt(user *us);
	user decrypt(user *us);
	void insert(string nam, string ph, string pass, string em_id)
	{
		user *temp = new user();
		user *head = new user();
		int index = char_checker(nam[0]);//indices will be formed after name
		head = U[index];
		if (user_exists(em_id, ph) == true)
		{
			cout << "\nUSER ALREADY EXISTS WITH SAME ID OR PHONE NUMBER. PRESS ANY KEY TO GET BACK TO MAIN MENU!";
			system("pause");
			M.user_interface();
		}
		if (temp == NULL && temp == NULL)
		{
			U[index]->name = nam;
			U[index]->phone = ph;
			U[index]->password = pass;
			U[index]->email_id = em_id;
			isempty = false;

		}
		else
		{
			temp->name = nam;
			temp->phone = ph;
			temp->password = pass;
			temp->email_id = em_id;
			encrypt(temp);
			temp->next = U[index];
			U[index] = temp;
			isempty = false;

		}


	}
	int char_checker(char ch)  //to find index
	{
		if (ch >= 'A'&&ch <= 'Z')
		{
			int index = (int)ch % 65;
		}
		else
		{
			int index = (int)ch % 97;
			//cout << div << endl;
			return index;
		}
	}
	void Display()
	{
		if (!isempty)
		{
			cout << endl << "USERNAME" << "\t" << "  EMAIL-ID  " << "\t\t" << "PASSWORD" << "\t" << "PHONE NUMBER" << endl;
			for (unsigned int i = 0; i < 26; i++)
			{
				user *temp = new user();
				temp = U[i];
				while (temp != NULL)
				{
					cout << temp->name << "\t\t" << temp->email_id << "\t" << temp->password << "\t\t" << temp->phone << "\t" << endl;
					temp = temp->next;
				}
			}
		}
		else
			cout << "\nRECORD IS EMPTY!\n";
	}
	void search_admin(string search_var)
	{

		bool found = false;
		user *null_pointer = new user();
		user *chain = new user();
		null_pointer = NULL;
		for (int i = 0; i < 26; i++)
		{
			user *temp = new user();   
			temp = U[i];

			chain = U[i];
			while (chain != NULL)
			{
				if (chain->email_id == search_var || chain->phone == search_var)
				{
					found = true;
					cout << "\nUSER FOUND!\n";
					cout << endl << "USERNAME" << "\t" << "  EMAIL-ID  " << "\t\t" << "PASSWORD" << "\t" << "PHONE NUMBER" << endl;
					cout << temp->name << "\t\t" << temp->email_id << "\t  " << temp->password << "\t\t" << temp->phone << "\t" << endl;
					cout << "\nPRESS ANY KEY TO RETURN TO ADMIN MENU...";
					system("pause");
					M.admin_panel();
				}
				chain = chain->next;
			}
		}


	}
	void search_user(string searchvar)
	{
		bool found = false;
		user *null_pointer = new user();
		user *chain = new user();
		null_pointer = NULL;
		for (int i = 0; i < 26; i++)
		{
			user *temp = new user();
			temp = U[i];

			chain = U[i];
			while (chain != NULL)
			{
				if (chain->email_id == searchvar || chain->phone == searchvar)
				{
					found = true;
					cout << "\nUSER FOUND!\n";
					cout << endl << "USERNAME" << "\t" << "  EMAIL-ID  " << "\t\t" << "PASSWORD" << "\t" << "PHONE NUMBER" << endl;
					cout << temp->name << "\t\t" << temp->email_id << "\t  " << temp->password << "\t\t" << temp->phone << "\t" << endl;
					cout << "\nPRESS ANY KEY TO RETURN TO ADMIN MENU...";
					system("pause");
					break;
				}
				chain = chain->next;
			}
		}


	}
	void delete_user(string search_var)
	{
		user *temp = new user();
		user *prev = new user();
		for (int i = 0; i < 26; i++)
		{
			
			
			if (U[i] != NULL)
			{

				if (U[i]->email_id == search_var || U[i]->phone == search_var)
				{

					if (U[i]->next == NULL)
					{
						U[i] = NULL;
						cout << "\nACCOUNT DELETED SUCCSSFULLY. PRESS ANY KEY TO RETURN TO ADMIN PANEL...";
						system("pause");
						M.admin_panel();

					}
					else
					{
						U[i] = U[i]->next;
						cout << "\nACCOUNT DELETED SUCCSSFULLY. PRESS ANY KEY TO RETURN TO ADMIN PANEL...";
						system("pause");
						M.admin_panel();
					}

				}
				temp = U[i];
				if (temp->next != NULL)
				{
					prev = temp;
					temp = temp->next;
				}
				while (temp != NULL)
				{
					if (temp->email_id == search_var || temp->phone == search_var)
					{
						if (temp->next != NULL)
						{
							temp = temp->next;
							prev->next = temp;
							temp = prev;
							cout << "\nACCOUNT DELETED SUCCSSFULLY. PRESS ANY KEY TO RETURN TO ADMIN PANEL...";
							system("pause");
							M.admin_panel();
						}
						else
						{
							prev->next = NULL;
							temp = prev;
							cout << "\nACCOUNT DELETED SUCCSSFULLY. PRESS ANY KEY TO RETURN TO ADMIN PANEL...";
							system("pause");
							M.admin_panel();
						}

					}
					if (temp->next != NULL)
					{
						temp = temp->next;
						prev = prev->next;
					}
					else
					{
						break;
					}
				}
			}
		}
	}
	bool user_exists(string email, string phone)
	{
		user *temp = new user();
		for (unsigned int i = 0; i < 26; i++)
		{
			temp = U[i];
			if (temp != NULL)
			{
				user *chainer = new user();
				chainer = temp;
				while (chainer != NULL)
				{
					if (chainer->email_id == email || chainer->phone == phone)
					{
						return true;
					}
					chainer = chainer->next;
				}
			}

		}
		return false;
	}
	void update_pass(string email, int index)
	{
		user *temp = new user();
		temp = U[index];
	again:
		string new_pass;
		cout << "\nENTER PASSWORD (4 DIGIT PIN):";
		char ch;
		unsigned int i = 0;
		bool sheet = false;
		while (i < 4)
		{
			ch = _getch();
			new_pass.push_back(ch);
			cout << '*';
			new_pass[i] = ch;
			i++;
		}
		if (!M.pin_validator(new_pass))
		{
			cout << "\nWRONG FOR OF INPUT. PRESS ANY KEY TO RETURN TO ENTER AGAIN.";
			system("pause");
			goto again;
		}
		while (temp != NULL)
		{
			if (temp->email_id == email)
			{

				temp->password = new_pass;
				cout << "\nPASWWORD UPDATE SUCCSSFULLY! LOGGING OUT OF YOUR ACCOUNT. PRESS ANY KEY TO RETURN TO MAIN MENU";
				system("pause");
				M.user_interface();
			}
			temp = temp->next;
		}
	}
	void update_usrnm(string email, int index)//not only updates but also relocates the user to the new hashed index
	{
	again:
		string newname;
		cout << "\nENTER YOUR NEW NAME:";
		cin >> newname;
		if (!M.name_validator(newname))
		{
			cout << "\nWRONG FOR OF INPUT. PRESS ANY KEY TO RETURN TO INPUT AGAIN";
			system("pause");
			goto again;
		}
		user *temp = new user();
		user *prev = new user();
		temp = U[index];
		if (U[index]->email_id == email)
		{
			user *rel = new user();
			U[index]->name = newname;
			rel = U[index];
			if (U[index]->next != NULL)
			{
				U[index] = U[index]->next;
			}
			else
			{
				U[index] = NULL;
			}
			int newindex = char_checker(newname[0]);
			if (newindex == index)
			{
				user *pp = new(user);
				pp = U[newindex];
				while (pp != NULL)
				{
					if (pp->email_id == email)
					{
						pp->name == newname;
						cout << "\nUSERNAME UPDATED. LOGGING OUT. PRESS ANY KEY TO RETURN TO MAIN MENU...\n";
						system("pause");
						M.user_interface();
					}
					pp = pp->next;

				}
			}
			if (U[newindex] != NULL)
			{
				rel->next = U[newindex];
				U[index] = rel;
				cout << "\nUSERNAME UPDATED. LOGGING OUT. PRESS ANY KEY TO RETURN TO MAIN MENU...\n";
				system("pause");
				M.user_interface();
			}
			else
			{
				U[newindex] = rel;
				cout << "\nUSERNAME UPDATED. LOGGING OUT. PRESS ANY KEY TO RETURN TO MAIN MENU...\n";
				system("pause");
				M.user_interface();
			}
		}
		else
		{
			temp = U[index]->next;
			prev = U[index];
			while (temp != NULL)
			{
				if (temp->email == email)
				{
					if (temp->next != NULL)
					{
						temp = temp->next;
						prev->next = temp;
						cout << "\nUSERNAME UPDATED. LOGGING OUT. PRESS ANY KEY TO RETURN TO MAIN MENU...\n";
						system("pause");
						M.user_interface();
					}
					else
					{
						temp = NULL;
						prev->next = NULL;
						cout << "\nUSERNAME UPDATED. LOGGING OUT. PRESS ANY KEY TO RETURN TO MAIN MENU...\n";
						system("pause");
						M.user_interface();
					}
				}
				prev = prev->next;
				temp = temp->next;
			}
		}


		cout << "\nUSERNAME UPDATE SUCCESSFULLY. LOGGING OUT. PRESS ANY KEY TO RETURN TO MAIN MENU";
		system("pause");
		M.user_interface();
	}
};
user main_class::encrypt(user *us)
{
	char ch;
	for (unsigned int i = 0; i < us->name.length(); i++)//name
	{
		if (i % 2 == 0 || i % 3 == 0)
		{
			us->nam[i] = us->name[i] + 26;
			apnd(us->nam);
			//temp_charuser[i] = ch;
		}
		else if (temp_charuser[i] == 32)
		{
			us->nam[i] = us->name[i] - 3;
			apnd(us->nam);
		}
		else if (us->name[i] >= 'A'&&us->name[i] <= 'Z')
		{
			us->nam[i] = tolower(us->name[i]);
			apnd(us->nam);
		}
		else if (us->name[i] >= 'a'&&us->name[i] <= 'z')
		{
			us->nam[i] = toupper(us->name[i]);
			apnd(us->nam);
		}
		else
		{
			ch = us->name[i] - 16;
			us->nam[i] = ch;
			apnd(us->nam);
		}

	}

	for (unsigned int i = 0; i < 4; i++)//pass
	{
		ch = us->password[i] - (1 + i + (i*i));
		us->pass[i] = ch;
		apnd(us->pass);
	}
	for (unsigned int i = 0; i < us->email_id.length(); i++)//email
	{
		ch = us->email_id[i] - 16;
		us->email[i] = ch;
		apnd(us->email);
	}
	for (unsigned int i = 0; i < us->phone.length(); i++)//phone number
	{
		ch = us->phone[i] - 20;
		us->ph[i] = ch;
		apnd(us->ph);
	}
	return *us;
}
user main_class::decrypt(user *us)
{
	char ch;
	for (unsigned int i = 0; i < us->name.length(); i++)//name
	{
		if (i % 2 == 0 || i % 3 == 0)
		{
			us->name[i] = us->nam[i] - 26;
		}
		else if (temp_charuser[i] == 35)
		{
			us->name[i] = us->nam[i] + 3;
		}
		else if (us->nam[i] >= 'A'&&us->nam[i] <= 'Z')
		{
			us->name[i] = tolower(us->nam[i]);
		}
		else if (us->nam[i] >= 'a'&&us->nam[i] <= 'z')
		{
			us->name[i] = toupper(us->nam[i]);
		}
		else
		{
			ch = us->nam[i] + 16;
			us->name[i] = ch;
		}

	}

	for (unsigned int i = 0; i < 4; i++)//pass
	{
		ch = us->pass[i] + (1 + i + (i*i));
		us->password[i] = ch;
	}
	for (unsigned int i = 0; i < us->email_id.length(); i++)//email
	{
		ch = us->email[i] + 16;
		us->email_id[i] = ch;
	}
	for (unsigned int i = 0; i < us->phone.length(); i++)//phone number
	{
		ch = us->ph[i] + 20;
		us->phone[i] = ch;
	}
	return *us;
}


main_class ahan;
void main_screen::user_interface()
{
	load();
	system("CLS");
	int choice;
	cout << "\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t  WELCOME TO ENCRYPTION/DECRYPTION SOFTWARE, PLEASE CHOOSE FURTHER OPTIONS:\n" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     1.LOGIN AS ADMIN" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     2.REGISTER NEW USER" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     3.LOGIN AS USER" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     0.Exit" << endl;
	cout << "\nENTER YOUR CHOICE:";
BRRRR:
	cin >> choice;
	cout << endl;
	if (choice == 1) {

		Login();
	}
	else if (choice == 2) {
		Add_account();
	}
	else if (choice == 3)
	{
		user_login();
	}
	else if (choice == 0)
	{
		cout << "\t\t\t\t\t\t\t\t\t     GOODBYE!";
		(exit);
	}
	else
	{
		cout << "\nINVALID CHOICE. PLEASE ENTER YOUR CHOICE FROM OPTIONS GIVEN ABOVE:";
		goto BRRRR;
	}
}


void main_screen::Add_account()
{
	string nam, pas, email_id, phone;
	cout << "TO REGISTER, PLEASE ENTER THE DATA REQUIRED" << endl;
ahha:
	cout << "ENTER USERNAME(20 CHARACTERS MAX):";
	cin >> nam;
	if (!name_validator(nam))
	{
		cout << "\nENTERED WRONG CREDENTIALS. ENTER ALL CREDENTIALS AGAIN!.\n";
		Add_account();
	}
ahha_2:
	cout << "ENTER E-MAIL(30 CHARACTERS MAX):";
	cin >> email_id;
	email_id_validator(email_id);
	if (!email_id_validator(email_id))
	{
		cout << "\nENTERED WRONG CREDENTIALS. ENTER ALL CREDENTIALS AGAIN!.\n";
		Add_account();
	}
	cout << "ENTER PASSWORD (4 DIGIT PIN):";
pass_jmp:
	char ch;
	unsigned int i = 0;
	while (i < 4)
	{
		ch = _getch();
		pas.push_back(ch);
		cout << '*';
		pas[i] = ch;
		i++;
	}
	if (!pin_validator(pas))
	{
		cout << "\nENTERED WRONG CREDENTIALS. ENTER ALL CREDENTIALS AGAIN!.\n";
		Add_account();
	}
ph_jmp:
	cout << "\nENTER PHONE NUMBER(11 DIGITS-START WITH 0):";
	cin >> phone;
	if (!phone_validator(phone))
	{
		cout << "\nENTERED WRONG CREDENTIALS. ENTER ALL CREDENTIALS AGAIN!.\n";
		Add_account();
	}
	ahan.insert(nam, phone, pas, email_id);
	cout << "\nACCOUNT REGISTERED SUCCESSFULLY!";
	user_interface();
}

void main_screen::Login() {
	string user, pass;
	cout << "ENTER USERNAME:";
	cin >> user;
	if (!name_validator(user))
	{
		Login();
	}
	cout << "\n";
	cout << "ENTER PASSWORD (4 DIGIT PIN):";
	char ch;
	unsigned int i = 0;
	bool sheet = false;
	while (i < 4)
	{
		ch = _getch();
		pass.push_back(ch);
		cout << '*';
		pass[i] = ch;
		i++;
	}
	if (!pin_validator(pass))
	{
		Login();
	}
	if (user == "filza")
	{
		if (pass == "1234")
		{
			cout << "\nSUCCESFULLY GRANTED ACCESS AS ADMIN. WELCOME!\n";
			sheet = true;
		}
	}
	else
	{
		cout << "\nWRONG USERNAME OR PASSWORD. ENTER CREDENTIALS AGAIN\n";
		Login();
	}

	if (sheet == true)
		admin_panel();
	else
	{
		cout << "\nWRONG USERNAME OR PASSWORD!" << endl;
		Login();
	}
}
void main_screen::user_login()
{
	string username, pass;
	cout << "ENTER USERNAME:";
	cin >> username;
	if (!name_validator(username))
	{
		user_login();
	}
	cout << "\n";
	cout << "ENTER PASSWORD (4 DIGIT PIN):";
	char ch;
	unsigned int i = 0;
	bool sheet = false;
	while (i < 4)
	{
		ch = _getch();
		pass.push_back(ch);
		cout << '*';
		pass[i] = ch;
		i++;
	}
	if (!pin_validator(pass))
	{
		user_login();
	}
	main_class CH;
	int index = CH.char_checker(username[0]);
	user *temp = new user();
	temp = U[index];
	while (temp != NULL)
	{
		if (temp->name == username && temp->password == pass)
		{
			user_panel(username, pass);
		}
		temp = temp->next;
	}
	cout << "NO SUCH USER FOUND. PRESS ANY KEY TO RETURN TO MAIN MENU.";
	user_interface();
}
void main_screen::admin_panel()
{
	main_class M1;
	system("CLS");
	int choice;
	cout << "\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t\tWelcome to Admin Panel, Please Choose Further Options:\n" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     1.DISPLAY ALL USERS" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     2.SEARCH A USER" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     3.DELETE A USER" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     4.LOGOUT" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     0.EXIT" << endl;
	cout << "\nENTER YOUR CHOICE:";
Boom:
	cin >> choice;
	if (choice == 1)
	{
		if (isempty)
		{
			cout << "\nTHERE IS NO RECORD. PRESS ANY KEY TO RETURN TO ADMIN PANEL...";
			system("pause");
			admin_panel();
		}
		ahan.Display();
		cout << "\nPRESS ANY KEY TO RETURN TO ADMIN MENU...";
		system("pause");
		system("CLS");
		admin_panel();
	}
	else if (choice == 2)
	{
		if (isempty)
		{
			cout << "\nTHERE IS NO RECORD. PRESS ANY KEY TO RETURN TO ADMIN PANEL...";
			system("pause");
			admin_panel();
		}
		string search_var;
		user *temp = new user();
		cout << "\nENTER A PHONE NUMBER OR E-MAIL ADDRESS TO SEARCH:";
		cin >> search_var;
		if (M1.user_exists(search_var, search_var))
		{
			ahan.search_admin(search_var);
			admin_panel();
		}
		else
		{
			cout << "NO SUCH USER FOUND IN RECORD. PRESS ANY KEY TO RETURN TO ADMIN PANEL...";
			system("pause");
			admin_panel();
		}
	}
	else if (choice == 3)
	{
		if (isempty)
		{
			cout << "\nTHERE IS NO RECORD. PRESS ANY KEY TO RETURN TO ADMIN PANEL...";
			system("pause");
			admin_panel();
		}
		string search_var;
		user *temp = new user();
		cout << "\nENTER A PHONE NUMBER OR E-MAIL ADDRESS TO DELETE:";
		cin >> search_var;
		if (M1.user_exists(search_var, search_var))
		{
			ahan.delete_user(search_var);
		}
		else
		{
			cout << "NO SUCH USER FOUND IN RECORD. PRESS ANY KEY TO RETURN TO ADMIN PANEL...";
			system("pause");
			admin_panel();
		}
	}
	else if (choice == 4)
	{
		system("CLS");
		user_interface();
	}
	else if (choice == 0)
	{
		cout << "\t\t\t\t\t\t\t\t\t     GOODBYE!";
		(exit);
	}
	else
	{
		cout << "\nINVALID CHOICE. PLEASE ENTER YOUR CHOICE FROM OPTIONS GIVEN ABOVE:";
		goto Boom;
	}
}
void main_screen::user_panel(string username, string pass)
{
	main_class M1;
	system("CLS");
	int choice;
	cout << "\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t\tWELCOME TO USER PANEL, PLEASE CHOOSE FURTHER OPTIONS:\n" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     1.UPDATE USERNAME" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     2.UPDATE PASSWORD" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     3.VIEW ACCOUNT DETAILS" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     4.LOGOUT" << endl;
	cout << "\t\t\t\t\t\t\t\t\t     0.EXIT" << endl;
	cout << "\nENTER YOUR CHOICE:";
PEWPEW:
	cin >> choice;
	if (choice == 2)
	{
		string emailer;
		int jindex = M1.char_checker(username[0]);
		cout << "ENTER YOUR EMAIL TO UPDATE YOUR PASSWORD";
		cin >> emailer;
		if (!email_id_validator(emailer))
		{
			cout << "\nWRONG FORM OF INPUT. PRESS ANY KEY TO RETURN TO USER PANEL";
			system("pause");
			user_panel(username, pass);
		}
		M1.update_pass(emailer, jindex);
	}
	else if (choice == 1)
	{
		string emailer;
		int jindex = M1.char_checker(username[0]);
		cout << "ENTER YOUR EMAIL TO UPDATE YOUR USRENAME";
		cin >> emailer;
		if (!email_id_validator(emailer))
		{
			cout << "\nWRONG FORM OF INPUT. PRESS ANY KEY TO RETURN TO USER PANEL";
			system("pause");
			user_panel(username, pass);
		}
		M1.update_usrnm(emailer, jindex);
	}
	else if (choice == 3)
	{
		string email;
		cout << "\nENTER YOUR EMAIL TO SEE YOUR ACCOUNT DETAILS:\n";
		cin >> email;
		if (email_id_validator(email))
		{
			M1.search_user(email);
			user_panel(username, pass);
		}
		else
		{
			cout << "\nNOT A VALID FORM OF INPUT. PRESS ANY KEY TO RETURN TO USER PANEL\n";
			system("pause");
			user_panel(username, pass);
		}
	}
	else if (choice == 4)
	{
		user_interface();
	}
	else if (choice == 0)
	{
		exit;
	}
	else
	{
		cout << "\nWRONG CHOICE. PRESS ANY KEY TO RETURN TO USER PANEL...\n";
		system("pause");
		user_panel(username, pass);
	}
}
void main_screen::gotoxy(int x, int y)
{
	COORD d;
	d.X = x;
	d.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), d);
}
void main_screen::load()
{
	char a = 254;
	gotoxy(10, 14);
	cout << "\n\n\n\n\n\t\t\t\t\t\t\t\t\t\tLoading" << endl;
	gotoxy(15, 16);
	cout << "\n\n\n\n\t\t\t\t\t\t\t\t\t ";
	for (int r = 1; r <= 20; r++)
	{
		for (int q = 0; q <= 10000000; q++);
		cout << a;
	}
}

bool main_screen::name_validator(string user)
{
	if (user.length() <= 20)
	{
		for (unsigned int i = 0; i < user.length(); i++)
		{
			if (user[i] >= 65 && user[i] <= 90)
			{

			}
			else if (user[i] == 32)
			{

			}
			else if (user[i] >= 97 && user[i] <= 122)
			{

			}
			else
			{
				cout << "\nINVALID CHARACTERS IN USERNAME. PLEASE ENTER NAME AGAIN WITH CAPITAL OR SMALLER ALPHABETS:";
				return false;
			}
		}
		return true;
	}
	else
	{
		cout << "\nUSERNAME CHARACTER LIMIT EXCEEDED. ENTER CREDENTIALS AGAIN:";
		return false;
	}
}
bool main_screen::pin_validator(string pass)
{
	for (unsigned int i = 0; i < pass.length(); i++)
	{
		if (pass[i] >= 48 && pass[i] <= 57)
		{

		}
		else
		{
			return false;
		}
	}
	return true;
}
bool main_screen::email_id_validator(string id)
{
	string temp1;
	unsigned int i;
	char ch;
	char temp2[20];
	char temp3[20] = { '@','g','m','a','i','l','.','c','o','m' };
	if (id.length() > 30 || id.length() <= 10)
	{
		return false;
	}
	unsigned int j = 0;
	for (i = id.length() - 10; i < id.length(); i++);
	{
		temp1[j] = id[i];
		j++;
	}
	for (i = 0; i < id.length() - 10; i++)
	{
		ch = id[i];//----
		temp2[i] = ch;
	}
	if ((id[0] <= 'A' && id[0] >= 'Z') || (id[0] <= 'a' && id[0] >= 'z') || (id[0] >= 48 && id[0] <= 57) || id[0] == '_')
	{
		return false;
	}
	for (unsigned int i = 0; i < id.length() - 10; i++)
	{
		if ((temp2[i] >= 'A' && temp2[0] <= 'Z') || (temp2[i] >= 'a' && temp2[i] <= 'z') || (temp2[i] >= 48 && temp2[i] <= 57) || temp2[i] == '@' || temp2[i] == '.')
		{

			return true;
		}
	}
	for (int i = 0; i < 10; i++)
	{
		if (temp2[i] != temp3[i])
		{
			cout << "\nINVALID E-MAIL FORMAT";
			return false;
		}
	}

	return true;
}
bool main_screen::phone_validator(string phone)
{
	if (phone.length() == 11)
	{
		for (unsigned int i = 0; i < 11; i++)
		{
			if (phone[i] <= 48 && phone[i] >= 57)
			{
				return false;
			}
		}
	}
	else
	{
		cout << "\nPLEASE ENTER AN 11 DIGIT PHONE NUMBER:";
		return false;
	}
	return true;
}
//////////////////////////////////////////////////////////////////////////////////
int main()
{
	main_screen M;
	main_class M2;
	ShowWindow(GetConsoleWindow(), SW_MAXIMIZE); // to run program in full screen
	M.user_interface();
	system("pause");
	return 0;
}
