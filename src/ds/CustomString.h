/*
This file contains the required functions to implement the custom string datatype using char strings.

*/

#pragma onces
#include <cstring>
#include <cstdlib>

class CustomString
{
private:
    char *data;
    int len;

public:
    // Constructors
    CustomString()
    {
        data = new char[1];
        len = 0;
        data[0] = '\0';
    }
    CustomString(const char *str)
    {
        if (str == nullptr)
        {
            len = 0;
            data = new char[1];
            data[0] = '\0';
        }
        else
        {
            len = static_cast<int>(strlen(str));
            data = new char[len + 1];
            strcpy(data, str);
        }
    }
    CustomString(const CustomString &other)
    {
        len = other.len;
        data = new char[len + 1];
        strcpy(data, other.data);
    }

    // Operator overloading
    CustomString &operator=(const CustomString &other)
    {
        if (this == &other)
        {
            return *this;
        }
        len = other.len;
        delete[] data;
        data = new char[len + 1];
        strcpy(data, other.data);
        return *this;
    }
    ~CustomString()
    {
        delete[] data;
        data = nullptr;
    }

    bool operator==(const CustomString &other) const
    {
        if (len != other.len)
        {
            return false;
        }
        else
        {
            bool flag = true;
            for (int i = 0; i < len + 1; i++)
            {
                if (data[i] != other.data[i])
                {
                    flag = false;
                }
            }
            return flag;
        }
        return false;
    }
    bool operator!=(const CustomString &other) const
    {
        return !(*this == other);
    }

    CustomString operator+(const CustomString &other)
    {
        CustomString s;
        delete[] s.data;
        s.len = len + other.len;
        s.data = new char[s.len + 1];
        strcpy(s.data, data);
        strcat(s.data, other.data);

        return s;
    }

    char *operator[](int index)
    {
        if (index > -1 && index < len)
        {
            return &data[index];
        }
        return nullptr;
    }
    bool operator<(const CustomString &other) const
    {
        return strcmp(data, other.data) < 0;
    }
    bool operator>(const CustomString &other) const
    {
        return strcmp(data, other.data) > 0;
    }

    // Other utility functions
    int length() const
    {
        return len;
    }
    bool isEmpty() const
    {
        return len == 0;
    }
    const char *c_str() const
    {
        return data;
    }
    CustomString toLower() const
    {
        CustomString s(*this);
        for (int i = 0; i < s.len; i++)
        {
            if (s.data[i] >= 'A' && s.data[i] <= 'Z')
            {
                s.data[i] += 32;
            }
        }

        return s;
    }
    int toInt() const
    {
        if (len == 0 || data == nullptr)
            return 0;
        return atoi(data);
    }

    double toDouble() const
    {
        if (len == 0 || data == nullptr)
            return 0.0;
        return atof(data);
    }
    CustomString trim() const
    {
        int start = 0;
        while (start < len && (data[start] == ' ' || data[start] == '\t' || data[start] == '\r' || data[start] == '\n'))
        {
            start++;
        }
        int end = len - 1;
        while (end >= start && (data[end] == ' ' || data[end] == '\t' || data[end] == '\r' || data[end] == '\n'))
        {
            end--;
        }
        if (start > end)
        {
            return CustomString("");
        }
        int newLen = end - start + 1;
        char *buffer = new char[newLen + 1];
        for (int i = 0; i < newLen; i++)
        {
            buffer[i] = data[start + i];
        }
        buffer[newLen] = '\0';
        CustomString result(buffer);
        delete[] buffer;
        return result;
    }
};