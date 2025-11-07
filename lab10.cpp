// include fstream for reading file
#include <fstream>
// include iostream for reading input
#include <iostream>
// include string for use of the string object
#include <string>
// include vector for storing the strings read from the file
#include <vector>

// read file function
std::vector<std::string> GetNumbersFromFile(std::string path)
{
    // initialize and open the filestream
    std::ifstream fileStream = std::ifstream();
    fileStream.open(path);

    // default lastchar to whitespace
    char lastChar = ' ';

    // initialize value storage vector
    std::vector<std::string> values = std::vector<std::string>();

    // loop until end of file
    while (!fileStream.eof())
    {
        // loop while we havent hit a value
        while (!fileStream.eof() && (lastChar == ' ' || lastChar == '\n' || lastChar == '\r'))
        {
            // skip character
            fileStream.get(lastChar);
        }

        // default value to empty
        std::string currentValue = "";

        // loop while we are still in the value
        while (!fileStream.eof() && !(lastChar == ' ' || lastChar == '\n' || lastChar == '\r'))
        {
            // append the new character and read the next character from file
            currentValue += lastChar;
            fileStream.get(lastChar);
        }

        // append the read value
        values.emplace_back(std::move(currentValue));
    }

    // close file stream
    fileStream.close();

    // return read values
    return values;
}

// number string validation function
bool ValidNumber(std::string value)
{
    // default to integral value
    bool integral = true;

    // loop through the length of the string
    for (int i = 0; i < value.length(); i++)
    {
        // if a character is not numerical or one of our symbols { . + - }, return false
        if ((value[i] < '0' || value[i] > '9') && (value[i] != '.' && value[i] != '+' && value[i] != '-'))
            return false;

        // if the value is a .
        if (value[i] == '.')
        {
            // if we have already found a . or the index is at the beginning or end return false
            if (!integral || i == value.length() - 1 || i == 0)
                return false;

            // remove integral status
            integral = false;

            // if the value to the left or right is not a number, return false
            if (value[i - 1] < '0' || value[i - 1] > '9' || value[i + 1] < '0' || value[i + 1] > '9')
                return false;
        }

        // if the index is not the first and we have a + or -, return false
        if (i > 0 && (value[i] == '+' || value[i] == '-'))
            return false;
    }

    // otherwise return true
    return true;
}

// add number strings function
std::string AddNumbers(std::string a, std::string b)
{
    // default a first and b first to 0 (first numerical index)
    int aFirst = 0;
    int bFirst = 0;
    // advance them if the first value is a + or -
    if (a[0] == '-' || a[0] == '+')
        aFirst++;
    if (b[0] == '-' || b[0] == '+')
        bFirst++;

    // while the first value is a 0
    while (a.length() > 1 && a[aFirst] == '0' && a[aFirst + 1] != '.')
    {
        // cut it out
        a = a.substr(0, aFirst) + a.substr(aFirst + 1);
    }
    // while the first value is a 0
    while (b.length() > 1 && b[bFirst] == '0' && b[bFirst + 1] != '.')
    {
        // cut it out
        b = b.substr(0, bFirst) + b.substr(bFirst + 1);
    }

    // if the values do not match sign, set subtraction mode
    bool subtract = a[0] == '-' && b[0] != '-' || a[0] != '-' && b[0] == '-';

    // if both values are negative, default negative to true
    bool negative = a[0] == '-' && b[0] == '-';

    // set adecimal and bdecimal to the index after the ones place
    int aDecimal = std::min(a.find('.'), a.length());
    int bDecimal = std::min(b.find('.'), b.length());

    // set length of integral portion to the position of the decimal minus the index of the first value
    int aLength = aDecimal - aFirst;
    int bLength = bDecimal - bFirst;

    // set ends to their length minus one
    int aEnd = a.length() - 1;
    int bEnd = b.length() - 1;

    // set decimal counts
    int aDecimals = aEnd - aDecimal;
    int bDecimals = bEnd - bDecimal;

    // if in subtraction mode
    if (subtract)
    {
        // if a is the negative value
        if (a[0] == '-')
        {
            // swap it with b, so that the subtracted value is second
            {
                std::string temp = a;
                a = b;
                b = temp;
            }
            {
                int temp = aLength;
                aLength = bLength;
                bLength = temp;

                temp = aDecimal;
                aDecimal = bDecimal;
                bDecimal = temp;

                temp = aDecimals;
                aDecimals = bDecimals;
                bDecimals = temp;

                temp = aFirst;
                aFirst = bFirst;
                bFirst = temp;

                temp = aEnd;
                aEnd = bEnd;
                bEnd = temp;
            }
        }

        // initialize negative confirmation bool to false
        bool confirmed = false;

        // after swapping, if a is less than b in length
        if (aLength < bLength)
        {
            // the result will be negative
            negative = true;
        }
        // and if they are the same length
        else if (aLength == bLength)
        {
            // loop through the values
            for (int i = 0; i < aLength; i++)
            {
                // if a is less than b
                if (a[aFirst + i] < b[bFirst + i])
                {
                    // set negative and break
                    negative = true;
                    // also lock in negative
                    confirmed = true;
                    break;
                }
                // if a is greater
                if (a[aFirst + i] > b[bFirst + i])
                {
                    // lock in positive
                    confirmed = true;
                    break;
                }
            }

            // if it hasn't been caught yet
            if (!confirmed)
            {
                // loop through the decimal values
                for (int i = 0; i < std::max(aDecimals, bDecimals); i++)
                {
                    // default values to 0
                    char aValue = '0';
                    char bValue = '0';

                    // fill values if they are specified
                    if (i < aDecimals)
                        aValue = a[aDecimal + 1 + i];
                    if (i < bDecimals)
                        bValue = b[bDecimal + 1 + i];

                    // if a is less than b
                    if (aValue < bValue)
                    {
                        // set negative and break
                        negative = true;
                        // also lock in negative
                        confirmed = true;
                        break;
                    }
                    // if a is greater than b
                    if (aValue > bValue)
                    {
                        // lock in positive
                        confirmed = true;
                        break;
                    }
                }
            }
        }

        // if negative final value was flagged
        if (negative)
        {
            // swap the values back so the larger value is first
            {
                std::string temp = a;
                a = b;
                b = temp;
            }
            {
                int temp = aLength;
                aLength = bLength;
                bLength = temp;

                temp = aDecimal;
                aDecimal = bDecimal;
                bDecimal = temp;

                temp = aDecimals;
                aDecimals = bDecimals;
                bDecimals = temp;

                temp = aFirst;
                aFirst = bFirst;
                bFirst = temp;

                temp = aEnd;
                aEnd = bEnd;
                bEnd = temp;
            }
        }
    }

    // initialize carrying to false
    bool carry = false;

    // initialize output to empty
    std::string output = "";

    // if there are any decimal values
    if (std::max(aDecimals, bDecimals) > 0)
    {
        // loop through the values
        for (int i = std::max(aDecimals, bDecimals); i > 0; i--)
        {
            // default values of both to zero
            char aValue = '0';
            char bValue = '0';

            // fill in the values if specified
            if (i + aDecimal < a.length())
                aValue = a[i + aDecimal];
            if (i + bDecimal < b.length())
                bValue = b[i + bDecimal];

            // default the new value to addition of the two values
            char newValue = aValue - '0' + bValue;
            // if subtraction mode set
            if (subtract)
            {
                // set the value to subtraction
                newValue = aValue + '0' - bValue;
                // if there is a carry
                if (carry)
                {
                    // unset carry
                    carry = false;
                    // apply carried subtraction
                    newValue--;
                }
                // if the new value is less that 0
                if (newValue < '0')
                {
                    // wrap the value
                    newValue += 10;
                    // mark for carry
                    carry = true;
                }
            }
            // in addition mode
            else
            {
                // if there is a carry
                if (carry)
                {
                    // unset carry
                    carry = false;
                    // apply carried one
                    newValue++;
                }
                // if the new value is greater than 9
                if (newValue > '9')
                {
                    // wrap the value
                    newValue -= 10;
                    // mark for carry
                    carry = true;
                }
            }

            // append the new character to the beginning of the output
            output = newValue + output;
        }
        // append the . to the beginning of the output
        output = "." + output;
    }

    // loop integral values
    for (int i = 0; i < std::max(aLength, bLength); i++)
    {
        // default values to zero
        char aValue = '0';
        char bValue = '0';
        // fill with given values if available
        if (i < aLength)
            aValue = a[aDecimal - i - 1];
        if (i < bLength)
            bValue = b[bDecimal - i - 1];

        // set the new value to the result of addition
        char newValue = aValue - '0' + bValue;
        // if in subtraction mode
        if (subtract)
        {
            // set the new value to the substraction result
            newValue = aValue + '0' - bValue;
            // if marked for carry
            if (carry)
            {
                // unset carry
                carry = false;

                // apply carried one
                newValue--;
            }
            // if below 0
            if (newValue < '0')
            {
                // wrap value
                newValue += 10;
                // mark carry
                carry = true;
            }
        }
        // addition mode
        else
        {
            // if marked for carry
            if (carry)
            {
                // unset carry
                carry = false;
                // increment one
                newValue++;
            }
            // if value beyond 9
            if (newValue > '9')
            {
                // wrap
                newValue -= 10;
                // mark for carry
                carry = true;
            }
        }

        // append the value to the beginning
        output = newValue + output;
    }

    // if there is a remaining carry
    if (carry)
    {
        // append the carried one
        output = "1" + output;
    }

    // if the output is greater than one character, and the first character is zero, and the second character is not the .
    while (output.length() > 1 && output[0] == '0' && output[1] != '.')
    {
        // remove leading zeroes
        output = output.substr(1);
    }

    // if negative result
    if (negative)
    {
        // append -
        output = "-" + output;
    }

    // return output
    return output;
}

int main()
{
    // prompt the user
    std::cout << "Enter the relative path of the input file:" << std::endl;
    // initialize input value
    std::string input = "";

    // get input
    std::getline(std::cin, input);

    // load values
    std::vector<std::string> values = GetNumbersFromFile(input);

    // loop through pairs
    for (int i = 0; i < values.size() / 2; i++)
    {
        // pull values into local variables
        std::string a = values[i * 2];
        std::string b = values[i * 2 + 1];

        // if one is invalid
        if (!ValidNumber(a) || !ValidNumber(b))
        {
            // warn user
            std::cout << "(" + a + ") + (" + b + ") cannot be computed as one or more of the values is invalid." << std::endl;
            // skip values
            continue;
        }

        // otherwise output the addition result
        std::cout << "(" + a + ") + (" + b + ") = " + AddNumbers(a, b) << std::endl;
    }

    // return
    return 0;
}