#include "query5.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <map>
#include <chrono>
#include <iomanip>

int main(int argc, char* argv[]) {
    auto t1 = std::chrono::high_resolution_clock::now();
    
    std::string r_name, start_date, end_date, table_path, result_path;
    int num_threads;

    if (!parseArgs(argc, argv, r_name, start_date, end_date, num_threads, table_path, result_path)) {
        std::cerr << "Failed to parse command line arguments." << std::endl;
        return 1;
    }

    std::cout << "Reading TPCH data..." << std::endl;
    auto t2 = std::chrono::high_resolution_clock::now();
    std::vector<std::map<std::string, std::string>> customer_data, orders_data, lineitem_data, supplier_data, nation_data, region_data;

    if (!readTPCHData(table_path, customer_data, orders_data, lineitem_data, supplier_data, nation_data, region_data)) {
        std::cerr << "Failed to read TPCH data." << std::endl;
        return 1;
    }
    auto t3 = std::chrono::high_resolution_clock::now();
    auto readTime = std::chrono::duration_cast<std::chrono::milliseconds>(t3 - t2);
    std::cout << "Data reading completed in " << readTime.count() << " ms" << std::endl;
    std::cout << "Customer records: " << customer_data.size() << std::endl;
    std::cout << "Orders records: " << orders_data.size() << std::endl;
    std::cout << "Lineitem records: " << lineitem_data.size() << std::endl;
    std::cout << "Supplier records: " << supplier_data.size() << std::endl;
    std::cout << "Nation records: " << nation_data.size() << std::endl;
    std::cout << "Region records: " << region_data.size() << std::endl;

    std::cout << "\nExecuting Query 5 with " << num_threads << " thread(s)..." << std::endl;
    auto t4 = std::chrono::high_resolution_clock::now();
    std::map<std::string, double> results;

    if (!executeQuery5(r_name, start_date, end_date, num_threads, customer_data, orders_data, lineitem_data, supplier_data, nation_data, region_data, results)) {
        std::cerr << "Failed to execute TPCH Query 5." << std::endl;
        return 1;
    }
    auto t5 = std::chrono::high_resolution_clock::now();
    auto queryTime = std::chrono::duration_cast<std::chrono::milliseconds>(t5 - t4);
    std::cout << "Query execution completed in " << queryTime.count() << " ms" << std::endl;

    if (!outputResults(result_path, results)) {
        std::cerr << "Failed to output results." << std::endl;
        return 1;
    }

    auto t6 = std::chrono::high_resolution_clock::now();
    auto totalTime = std::chrono::duration_cast<std::chrono::milliseconds>(t6 - t1);
    
    std::cout << "\nTotal runtime: " << totalTime.count() << " ms (" 
              << std::fixed << std::setprecision(2) << totalTime.count() / 1000.0 << " seconds)" << std::endl;
    std::cout << "TPCH Query 5 implementation completed." << std::endl;
    return 0;
} 