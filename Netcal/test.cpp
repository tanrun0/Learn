#include <iostream>
#include <jsoncpp/json/json.h>

int main() {
    // 创建一个JSON对象
    Json::Value root;
    root["name"] = "测试程序";
    root["version"] = 1.0;
    root["is_valid"] = true;
    
    // 添加数组
    Json::Value array;
    array.append("JSON解析");
    array.append("JSON生成");
    root["features"] = array;
    
    // 将JSON对象转换为字符串并输出
    Json::StyledWriter writer;
    std::string json_str = writer.write(root);
    std::cout << "生成的JSON内容:\n" << json_str << std::endl;
    
    // 解析JSON字符串测试
    Json::Reader reader;
    Json::Value parsed_root;
    bool parse_success = reader.parse(json_str, parsed_root);
    
    if (parse_success) {
        std::cout << "\n解析结果验证:\n";
        std::cout << "名称: " << parsed_root["name"].asString() << std::endl;
        std::cout << "版本: " << parsed_root["version"].asDouble() << std::endl;
        std::cout << "是否有效: " << (parsed_root["is_valid"].asBool() ? "是" : "否") << std::endl;
        
        std::cout << "功能列表: ";
        for (const auto& feature : parsed_root["features"]) {
            std::cout << feature.asString() << " ";
        }
        std::cout << std::endl;
        
        std::cout << "\njsoncpp 库安装成功并可正常使用！" << std::endl;
        return 0;
    } else {
        std::cerr << "JSON解析失败，可能是库安装问题！" << std::endl;
        return 1;
    }
}
