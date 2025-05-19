#include "comm.hpp"

int main()
{
    Link Client(PATH, FILENAME);
    Client.LinkForWrite();
    Client.Write();
    Client.Close();
}