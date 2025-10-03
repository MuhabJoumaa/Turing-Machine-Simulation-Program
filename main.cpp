#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

enum State { q1, q2, q3, q4, q5, q6, q7, q8, q9, HALT };

class TuringMachine
{
private:
    string tape;
    int head;
    State state;

public:
    TuringMachine(const string& unaryNumbersSequence)
    {
        this->tape = "     " + unaryNumbersSequence + "     ";
        this->head = 5;
        this->state = q1;
    }

    void run()
    {
        while (this->state != HALT)
        {
            char symbol = this->tape[this->head];
            switch (this->state)
            {
            case q1:
                //cout << "q1";
                if (symbol == '1' || symbol == '+')
                {
                    this->head++;
                }
                else if (symbol == ' ')
                {
                    this->tape[this->head] = '=';
                    this->head--;
                    this->state = q2;
                }
                break;
            case q2:
                //cout << "q2";
                if (symbol == '1' || symbol == '+' || symbol == '=' || symbol == 'b')
                {
                    this->head--;
                }
                else if (symbol == 'a' || symbol == ' ')
                {
                    this->head++;
                    this->state = q3;
                }
                break;
            case q3:
                //cout << "q3";
                if (symbol == '1')
                {
                    this->tape[this->head] = 'a';
                    this->head++;
                    this->state = q4;
                }
                else if (symbol == '+')
                {
                    this->head++;
                    this->state = q5;
                }
                break;
            case q4:
                //cout << "q4";
                if (symbol == '1')
                {
                    this->head++;
                }
                else if (symbol == '+')
                {
                    this->head++;
                    this->state = q8;
                }
                break;
            case q5:
                //cout << "q5";
                if (symbol == '1' || symbol == '=' || symbol == 'b')
                {
                    this->head++;
                }
                else if (symbol == ' ')
                {
                    this->head--;
                    this->state = q6;
                }
                break;
            case q6:
                //cout << "q6";
                if (symbol == '1' || symbol == '+' || symbol == '=')
                {
                    this->head--;
                }
                else if (symbol == 'a' || symbol == 'b')
                {
                    this->tape[this->head] = '1';
                    this->head--;
                }
                else if (symbol == ' ')
                {
                    this->head++;
                    this->state = q7;
                }
                break;
            case q7:
                //cout << "q7";
                if (symbol == '1')
                {
                    this->state = HALT;
                }
                break;
            case q8:
                //cout << "q8";
                if (symbol == '1')
                {
                    this->tape[this->head] = 'b';
                    this->head++;
                    this->state = q9;
                }
                else if (symbol == '=')
                {
                    this->head++;
                    this->state = q5;
                }
                else if (symbol == 'b')
                {
                    this->head++;
                }
                break;
            case q9:
                //cout << "q9";
                if (symbol == '1' || symbol == '=')
                {
                    this->head++;
                }
                else if (symbol == ' ')
                {
                    this->tape[this->head] = '1';
                    this->head--;
                    this->state = q2;
                }
                break;
            default:
                break;
            }
        }
    }

    void printTape()
    {
        this->tape.erase(remove_if(this->tape.begin(), this->tape.end(), ::isspace), this->tape.end());
        cout << this->tape;
    }
};

int main()
{
    string unaryNumbersSequence;
    cout << "Enter the sequence of unary numbers (for example 1111+11): ";
    cin >> unaryNumbersSequence;
    TuringMachine tm(unaryNumbersSequence);
    tm.run();
    tm.printTape();
    return 0;
}
