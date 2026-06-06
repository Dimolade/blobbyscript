#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>

namespace LangBlobby
{
    class DataCont
    {
    public:
        std::vector<std::string> data;
        int iteration = 0;

        std::string Advance()
        {
            if (data.size() <= iteration) return "";
            std::string tor = data[iteration];
            iteration++;
            return tor;
        }

        std::string Peek()
        {
            if (data.size() <= iteration) return "";
            std::string tor = data[iteration];
            return tor;
        }

        std::string Current()
        {
            if (iteration >= data.size()) return "";
            return data[iteration];
        }

        void push_back(std::string pb)
        {
            data.push_back(pb);
        }

        void PrintNear(int amount)
        {
            int start = std::max(0, iteration - amount);

            int end = std::min(static_cast<int>(data.size()) - 1, iteration + amount);

            for (int i = start; i <= end; i++)
            {
                if (i == iteration)
                {
                    std::cout << "[" << data[i] << "] ";
                }
                else
                {
                    std::cout << data[i] << " ";
                }
            }
            std::cout << std::endl;
        }
    };

    class Tokenizer
    {
    public:
        DataCont tokens;
        bool IsSeperate(char c)
        {
            switch (c)
            {
                case ']':
                case '[':
                case '}':
                case '{':
                case ')':
                case '(':
                case ',':
                case '.':
                case '/':
                case '*':
                case '+':
                case '-':
                case ':':
                case ';':
                case '#':
                case '<':
                case '>':
                case '\"':
                case '\'':
                case '\\':
                case '=':
                case '!':
                    return true;
            }
            return false;
        }
        void tokenize(std::string in)
        {
            std::string buffer = "";
            for (int i = 0; i < in.length(); i++)
            {
                if (in[i] == '/' && i + 1 < in.length() && in[i+1] == '/')
                {
                    if (!buffer.empty()) {
                        tokens.push_back(buffer);
                        buffer = "";
                    }
                    while (i < in.length() && in[i] != '\n') {
                        i++;
                    }
                    continue;
                }
                if (in[i] == ' ' || in[i] == '\n')
                {
                    if (buffer != "")
                    {
                        tokens.push_back(buffer);
                        buffer = "";
                    }
                    continue;
                }
                if (in[i] == '"')
                {
                    i++;

                    while (i < in.size())
                    {
                        if (in[i] == '\\')
                        {
                            i++;
                            if (i >= in.size()) break;

                            switch (in[i])
                            {
                                case 'n': buffer += '\n'; break;
                                case 't': buffer += '\t'; break;
                                case '\\': buffer += '\\'; break;
                                case '"': buffer += '"'; break;
                                default: buffer += in[i]; break;
                            }
                        }
                        else if (in[i] == '"')
                        {
                            tokens.push_back(buffer);
                            buffer.clear();
                            break;
                        }
                        else
                        {
                            buffer += in[i];
                        }

                        i++;
                    }

                    continue;
                }
                if (IsSeperate(in[i]))
                {
                    if (buffer != "")
                    {
                        tokens.push_back(buffer);
                        buffer = "";
                    }
                    tokens.push_back(std::string("")+in[i]);
                    continue;
                }
                buffer += in[i];
            }
            if (buffer != "")
            {
                tokens.push_back(buffer);
                buffer = "";
            }
        }
    };
}