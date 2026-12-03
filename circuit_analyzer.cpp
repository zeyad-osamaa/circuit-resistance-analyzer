#include <iostream>
#include <string>
#include <cstdlib>
#include <stdexcept>
using namespace std;

const int MAX_RESISTORS = 20;

float series_calculator(float resistance[], int count);
float parallel_calculator(float resistance[], int count);
float circuit_conditions(const string& input, int& tracker);
void input_error(const string& message);

int main()
{
    cout << "Enter the circuit: ";
    string input;
    if (!getline(cin, input) || input.empty())
    {
        input_error("Incorrect Input");
    }
    int tracker = 0;
    float total_resistance = circuit_conditions(input, tracker);
    cout << "The total resistance= " << total_resistance << " ohms" << endl;
    return 0;
}

float series_calculator(float resistance[], int count)
{
    float summation = 0;
    for (int i = 0; i < count; i++)
    {
        summation += resistance[i];
    }
    return summation;
}

float parallel_calculator(float resistance[], int count)
{
    float recop_summation = 0;
    for (int i = 0; i < count; i++)
    {
        recop_summation += 1.0 / resistance[i];
    }
    return 1.0 / recop_summation;
}

void input_error(const string& message)
{
    cout << message << endl;
    exit(1);
}

// Parses one S/P block starting at input[tracker] and returns its equivalent
// resistance. Nested blocks are handled by recursion. Each block ends with 'e'.
float circuit_conditions(const string& input, int& tracker)
{
    float resistance[MAX_RESISTORS];
    int count = 0;
    char connection_type = input[tracker++];

    while (tracker < (int)input.length())
    {
        if ((input[tracker] >= '0' && input[tracker] <= '9') || input[tracker] == '.')
        {
            string values;
            while (tracker < (int)input.length() &&
                   ((input[tracker] >= '0' && input[tracker] <= '9') || input[tracker] == '.'))
            {
                values += input[tracker++];
            }
            if (count >= MAX_RESISTORS)
            {
                input_error("Too many resistors in one block (max 20)");
            }
            try
            {
                resistance[count++] = stof(values);
            }
            catch (const exception&)
            {
                input_error("Wrong Description");
            }
        }
        else if (input[tracker] == 'S' || input[tracker] == 'P' ||
                 input[tracker] == 's' || input[tracker] == 'p')
        {
            if (count >= MAX_RESISTORS)
            {
                input_error("Too many resistors in one block (max 20)");
            }
            resistance[count++] = circuit_conditions(input, tracker);
        }
        else if (input[tracker] == 'e')
        {
            tracker++;
            break;
        }
        else if (input[tracker] == ' ' || input[tracker] == ',')
        {
            tracker++;
        }
        else
        {
            input_error("Wrong Description");
        }
    }

    switch (connection_type)
    {
    case 'S':
    case 's':
        if (count < 1)
        {
            input_error("Incorrect Input");
        }
        return series_calculator(resistance, count);

    case 'P':
    case 'p':
        if (count < 2)
        {
            input_error("Incorrect Input");
        }
        return parallel_calculator(resistance, count);

    default:
        input_error("Incorrect Input");
    }
    return 0; // unreachable, input_error exits
}
