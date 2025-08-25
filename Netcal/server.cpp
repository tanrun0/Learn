#include "Common.hpp"
using namespace Log;
int main(int argc, char * argv[])
{
    if(argc != 2)
    {
        LOG(LogLevel::FATAL) << "Usage: " << argv[0] << " port";
        exit(USAGE_ERR);
    }
    
    return 0;
}