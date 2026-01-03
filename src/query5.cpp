#include "query5.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstring>
#include <chrono>
#include <set>
#include <vector>
#include <map>
#include <iomanip>

bool parseArgs(int argc, char* argv[], std::string& r_name, std::string& start_date, std::string& end_date, int& num_threads, std::string& table_path, std::string& result_path) {
    for (int idx = 1; idx < argc; idx += 2) {
        if (idx + 1 >= argc) {
            std::cerr << "Missing value for argument: " << argv[idx] << std::endl;
            return false;
        }
        
        if (strcmp(argv[idx], "--r_name") == 0) {
            r_name = argv[idx + 1];
        } else if (strcmp(argv[idx], "--start_date") == 0) {
            start_date = argv[idx + 1];
        } else if (strcmp(argv[idx], "--end_date") == 0) {
            end_date = argv[idx + 1];
        } else if (strcmp(argv[idx], "--threads") == 0) {
            num_threads = std::stoi(argv[idx + 1]);
        } else if (strcmp(argv[idx], "--table_path") == 0) {
            table_path = argv[idx + 1];
        } else if (strcmp(argv[idx], "--result_path") == 0) {
            result_path = argv[idx + 1];
        } else {
            std::cerr << "Unknown argument: " << argv[idx] << std::endl;
            return false;
        }
    }
    
    if (r_name.empty() || start_date.empty() || end_date.empty() || table_path.empty() || result_path.empty() || num_threads <= 0) {
        std::cerr << "Missing required arguments." << std::endl;
        return false;
    }
    
    return true;
}

std::vector<std::string> parseTPCHLine(const std::string& line) {
    std::vector<std::string> tokens;
    std::stringstream stream(line);
    std::string token;
    
    while (std::getline(stream, token, '|')) {
        tokens.push_back(token);
    }
    
    return tokens;
}

std::string buildFilePath(const std::string& path, const std::string& fname) {
    if (path.empty()) {
        return fname;
    }
    char sep = '/';
#ifdef _WIN32
    sep = '\\';
#endif
    if (path.back() == '/' || path.back() == '\\') {
        return path + fname;
    }
    return path + sep + fname;
}

bool readTPCHData(const std::string& table_path, std::vector<std::map<std::string, std::string>>& customer_data, std::vector<std::map<std::string, std::string>>& orders_data, std::vector<std::map<std::string, std::string>>& lineitem_data, std::vector<std::map<std::string, std::string>>& supplier_data, std::vector<std::map<std::string, std::string>>& nation_data, std::vector<std::map<std::string, std::string>>& region_data) {
    std::ifstream custFile(buildFilePath(table_path, "customer.tbl"));
    if (!custFile.is_open()) {
        std::cerr << "Failed to open customer.tbl" << std::endl;
        return false;
    }
    std::string lineStr;
    while (std::getline(custFile, lineStr) && !lineStr.empty()) {
        auto parts = parseTPCHLine(lineStr);
        if (parts.size() >= 4) {
            std::map<std::string, std::string> rec;
            rec["c_custkey"] = parts[0];
            rec["c_nationkey"] = parts[3];
            customer_data.push_back(rec);
        }
    }
    custFile.close();
    
    std::ifstream ordFile(buildFilePath(table_path, "orders.tbl"));
    if (!ordFile.is_open()) {
        std::cerr << "Failed to open orders.tbl" << std::endl;
        return false;
    }
    while (std::getline(ordFile, lineStr) && !lineStr.empty()) {
        auto parts = parseTPCHLine(lineStr);
        if (parts.size() >= 5) {
            std::map<std::string, std::string> rec;
            rec["o_orderkey"] = parts[0];
            rec["o_custkey"] = parts[1];
            rec["o_orderdate"] = parts[4];
            orders_data.push_back(rec);
        }
    }
    ordFile.close();
    
    std::ifstream lineFile(buildFilePath(table_path, "lineitem.tbl"));
    if (!lineFile.is_open()) {
        std::cerr << "Failed to open lineitem.tbl" << std::endl;
        return false;
    }
    while (std::getline(lineFile, lineStr) && !lineStr.empty()) {
        auto parts = parseTPCHLine(lineStr);
        if (parts.size() >= 7) {
            std::map<std::string, std::string> rec;
            rec["l_orderkey"] = parts[0];
            rec["l_suppkey"] = parts[2];
            rec["l_extendedprice"] = parts[5];
            rec["l_discount"] = parts[6];
            lineitem_data.push_back(rec);
        }
    }
    lineFile.close();
    
    std::ifstream suppFile(buildFilePath(table_path, "supplier.tbl"));
    if (!suppFile.is_open()) {
        std::cerr << "Failed to open supplier.tbl" << std::endl;
        return false;
    }
    while (std::getline(suppFile, lineStr) && !lineStr.empty()) {
        auto parts = parseTPCHLine(lineStr);
        if (parts.size() >= 4) {
            std::map<std::string, std::string> rec;
            rec["s_suppkey"] = parts[0];
            rec["s_nationkey"] = parts[3];
            supplier_data.push_back(rec);
        }
    }
    suppFile.close();
    
    std::ifstream natFile(buildFilePath(table_path, "nation.tbl"));
    if (!natFile.is_open()) {
        std::cerr << "Failed to open nation.tbl" << std::endl;
        return false;
    }
    while (std::getline(natFile, lineStr) && !lineStr.empty()) {
        auto parts = parseTPCHLine(lineStr);
        if (parts.size() >= 3) {
            std::map<std::string, std::string> rec;
            rec["n_nationkey"] = parts[0];
            rec["n_name"] = parts[1];
            rec["n_regionkey"] = parts[2];
            nation_data.push_back(rec);
        }
    }
    natFile.close();
    
    std::ifstream regFile(buildFilePath(table_path, "region.tbl"));
    if (!regFile.is_open()) {
        std::cerr << "Failed to open region.tbl" << std::endl;
        return false;
    }
    while (std::getline(regFile, lineStr) && !lineStr.empty()) {
        auto parts = parseTPCHLine(lineStr);
        if (parts.size() >= 2) {
            std::map<std::string, std::string> rec;
            rec["r_regionkey"] = parts[0];
            rec["r_name"] = parts[1];
            region_data.push_back(rec);
        }
    }
    regFile.close();
    
    return true;
}

bool dateGreaterOrEqual(const std::string& d1, const std::string& d2) {
    return d1 >= d2;
}

bool dateLess(const std::string& d1, const std::string& d2) {
    return d1 < d2;
}

bool executeQuery5(const std::string& r_name, const std::string& start_date, const std::string& end_date, int num_threads, const std::vector<std::map<std::string, std::string>>& customer_data, const std::vector<std::map<std::string, std::string>>& orders_data, const std::vector<std::map<std::string, std::string>>& lineitem_data, const std::vector<std::map<std::string, std::string>>& supplier_data, const std::vector<std::map<std::string, std::string>>& nation_data, const std::vector<std::map<std::string, std::string>>& region_data, std::map<std::string, double>& results) {
    std::set<std::string> validRegions;
    for (const auto& reg : region_data) {
        if (reg.find("r_name") != reg.end() && reg.at("r_name") == r_name) {
            if (reg.find("r_regionkey") != reg.end()) {
                validRegions.insert(reg.at("r_regionkey"));
            }
        }
    }
    
    if (validRegions.empty()) {
        std::cerr << "No region found with name: " << r_name << std::endl;
        return false;
    }
    
    std::map<std::string, std::pair<std::string, std::string>> natMap;
    for (const auto& nat : nation_data) {
        if (nat.find("n_nationkey") != nat.end() && nat.find("n_name") != nat.end() && nat.find("n_regionkey") != nat.end()) {
            std::string regKey = nat.at("n_regionkey");
            if (validRegions.find(regKey) != validRegions.end()) {
                natMap[nat.at("n_nationkey")] = std::make_pair(nat.at("n_name"), regKey);
            }
        }
    }
    
    std::map<std::string, std::string> custMap;
    for (const auto& cust : customer_data) {
        if (cust.find("c_custkey") != cust.end() && cust.find("c_nationkey") != cust.end()) {
            custMap[cust.at("c_custkey")] = cust.at("c_nationkey");
        }
    }
    
    std::map<std::string, std::string> suppMap;
    for (const auto& supp : supplier_data) {
        if (supp.find("s_suppkey") != supp.end() && supp.find("s_nationkey") != supp.end()) {
            suppMap[supp.at("s_suppkey")] = supp.at("s_nationkey");
        }
    }
    
    std::map<std::string, std::pair<std::string, std::string>> ordMap;
    for (const auto& ord : orders_data) {
        if (ord.find("o_orderkey") != ord.end() && ord.find("o_custkey") != ord.end() && ord.find("o_orderdate") != ord.end()) {
            std::string oDate = ord.at("o_orderdate");
            if (dateGreaterOrEqual(oDate, start_date) && dateLess(oDate, end_date)) {
                ordMap[ord.at("o_orderkey")] = std::make_pair(ord.at("o_custkey"), oDate);
            }
        }
    }
    
    std::map<std::string, double> finalResults;
    
    auto processData = [&](int start, int end, std::map<std::string, double>& localRes) {
        for (int j = start; j < end; j++) {
            const auto& item = lineitem_data[j];
            
            if (item.find("l_orderkey") == item.end() || item.find("l_suppkey") == item.end() || 
                item.find("l_extendedprice") == item.end() || item.find("l_discount") == item.end()) {
                continue;
            }
            
            std::string ordKey = item.at("l_orderkey");
            std::string supKey = item.at("l_suppkey");
            
            if (ordMap.find(ordKey) == ordMap.end()) {
                continue;
            }
            
            std::string custKey = ordMap[ordKey].first;
            
            if (custMap.find(custKey) == custMap.end()) {
                continue;
            }
            
            std::string custNat = custMap[custKey];
            
            if (suppMap.find(supKey) == suppMap.end()) {
                continue;
            }
            
            std::string supNat = suppMap[supKey];
            
            if (custNat != supNat) {
                continue;
            }
            
            if (natMap.find(supNat) == natMap.end()) {
                continue;
            }
            
            std::string natName = natMap[supNat].first;
            
            double price = std::stod(item.at("l_extendedprice"));
            double disc = std::stod(item.at("l_discount"));
            double rev = price * (1.0 - disc);
            
            localRes[natName] += rev;
        }
    };
    
    if (num_threads == 1) {
        processData(0, lineitem_data.size(), finalResults);
    } else {
        int chunkSize = lineitem_data.size() / num_threads;
        std::vector<std::map<std::string, double>> threadResults(num_threads);
        
        for (int t = 0; t < num_threads; t++) {
            int startPos = t * chunkSize;
            int endPos = (t == num_threads - 1) ? lineitem_data.size() : (t + 1) * chunkSize;
            processData(startPos, endPos, threadResults[t]);
        }
        
        for (const auto& res : threadResults) {
            for (const auto& p : res) {
                finalResults[p.first] += p.second;
            }
        }
    }
    
    results = finalResults;
    
    return true;
}

bool outputResults(const std::string& result_path, const std::map<std::string, double>& results) {
    std::vector<std::pair<std::string, double>> sorted;
    for (const auto& p : results) {
        sorted.push_back(p);
    }
    
    std::sort(sorted.begin(), sorted.end(), 
        [](const std::pair<std::string, double>& x, const std::pair<std::string, double>& y) {
            return x.second > y.second;
        });
    
    std::ofstream outFile(result_path);
    if (!outFile.is_open()) {
        std::cerr << "Failed to open result file: " << result_path << std::endl;
        return false;
    }
    
    outFile << "n_name\trevenue" << std::endl;
    
    for (const auto& p : sorted) {
        outFile << p.first << "\t" << std::fixed << std::setprecision(2) << p.second << std::endl;
    }
    
    outFile.close();
    
    std::cout << "Results:" << std::endl;
    std::cout << "n_name\trevenue" << std::endl;
    for (const auto& p : sorted) {
        std::cout << p.first << "\t" << std::fixed << std::setprecision(2) << p.second << std::endl;
    }
    
    return true;
} 