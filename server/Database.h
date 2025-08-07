#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>
#include <map>

struct sqlite3;

class Database {
private:
    sqlite3* db_;

    void createTables();

public:
    Database(const std::string& dbPath);
    ~Database();

    bool addClient(const std::string& clientId, const std::string& ip);
    bool addTask(const std::string& clientId, const std::string& source, 
                 const std::string& dest, const std::string& options);
    bool addLog(const std::string& clientId, const std::string& message, 
                const std::string& level = "INFO");
};

#endif