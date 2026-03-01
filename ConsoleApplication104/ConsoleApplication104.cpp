#include<iostream>
#include<string.h>
#include<stack>
using namespace std;

// Function to return precedence of operators
int prec(char c)
{
	if (c == '^')
		return 3;
	else if (c == '/' || c == '*')
		return 2;
	else if (c == '+' || c == '-')
		return 1;
	else
		return -1;
}

// function to check if character is operator or not
bool isOperator(char x)
{
	switch (x) {
	case '+':
	case '-':
	case '/':
	case '*':
		return true;
	}
	return false;
}


//no paranthesis

string infixToPrefix(string str)
{
	stack<char> st;
	string result;

	// complete the code between the two hashed lines
	// Which takes the user input string (infix expression)
	// and convert it to the corresponding postfix expression
	// using a stack.
	// Note: This conversion assumes no parentheses in
	// the infix expression
	// Beginning of Your Code //

	for (int i = str.length() - 1; i >= 0; i--) {
		if (isOperator(str[i])) {

			if (st.empty())
				st.push(str[i]);

			else if (prec(str[i]) > prec(st.top()))
				st.push(str[i]);

			else {
				while (!st.empty() && (prec(st.top()) >= prec(str[i]))) {
					result += st.top();
					st.pop();
				}
				st.push(str[i]);
			}
		}
		else
			result += str[i];
	}



	while (!st.empty()) {
		result += st.top();
		st.pop();
	}

	for (int i = 0; i < str.length(); i++) {
		st.push(result[i]);
	}
	for (int i = 0; i < str.length(); i++) {
		result[i] = st.top();
		st.pop();
	}


	// End of your code

	cout << "result = " << result << endl;
	return result;
}


//paranthesis



string infixToPrefix2(string str)
{
	stack<char> st;
	string result;

	//*for : open
	for (int i = str.length() - 1; i >= 0; i--) {

		//*1 : open
		if (isOperator(str[i])) {

			//*2 : open
			if (st.empty())
				st.push(str[i]);
			else if (st.top() == ')')
				st.push(str[i]);

			else {

				//*3 : open
				if (prec(str[i]) > prec(st.top()))
					st.push(str[i]);
				else {
					while ((!st.empty()) && (prec(str[i]) <= prec(st.top())) && (st.top() != ')')) {
						result += st.top();
						st.pop();
					}

					st.push(str[i]);
				}
				//*3 : close
			}
			//*2 : close

		}

		else if (str[i] == '(') {
			while ((st.top() != ')')) {
				result += st.top();
				st.pop();
			}
			st.pop();
		}


		else if (str[i] == ')')
			st.push(str[i]);

		else
			result += str[i];
		//*1 : close

	}
	//*for : close

	while (!st.empty()) {
		result += st.top();
		st.pop();
	}

	for (int i = 0; i < result.length(); i++) {
		st.push(result[i]);
	}
	for (int i = 0; i < result.length(); i++) {
		result[i] = st.top();
		st.pop();
	}


	// End of your code

	cout << "result = " << result << endl;
	return result;
}




int main() {

	string s1 = "2+3*1-9";
	infixToPrefix(s1);

	string s2 = "(2+3)*1-9";
	infixToPrefix2(s2);

}