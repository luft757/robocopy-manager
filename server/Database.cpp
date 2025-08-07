#include "Database.h"
#include "dependencies/sqlite3.h"
#include <iostream>

Database::Database(const std::string& dbPath) : db_(nullptr) {
    int rc = sqlite3_open(dbPath.c_str(), &db_);
    if (rc) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(db_) << std::endl;
    } else {
        createTables();
    }
}

Database::~Database() {
    if (db_) {
        sqlite3_close(db_);
    }
}

void Database::createTables() {
    const char* sql = R"(
        CREATE TABLE IF NOT EXISTS clients (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            client_id TEXT UNIQUE,
            ip_address TEXT,
            last_seen DATETIME DEFAULT CURRENT_TIMESTAMP,
            status TEXT DEFAULT 'online'
        );
        
        CREATE TABLE IF NOT EXISTS tasks (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            client_id TEXT,
            source_path TEXT,
            dest_path TEXT,
            options TEXT,
            schedule TEXT,
            status TEXT DEFAULT 'pending',
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            completed_at DATETIME
        );
        
        CREATE TABLE IF NOT EXISTS logs (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            client_id TEXT,
            task_id INTEGER,
            message TEXT,
            level TEXT DEFAULT 'INFO',
            timestamp DATETIME DEFAULT CURRENT_TIMESTAMP
        );
    )";

    char* errMsg = 0;
    int rc = sqlite3_exec(db_, sql, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }
}

bool Database::addClient(const std::string& clientId, const std::string& ip) {
    const char* sql = "INSERT OR REPLACE INTO clients (client_id, ip_address, last_seen, status) VALUES (?, ?, datetime('now'), 'online')";
    sqlite3_stmt* stmt;
    
    int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) return false;
    
    sqlite3_bind_text(stmt, 1, clientId.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, ip.c_str(), -1, SQLITE_STATIC);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    return rc == SQLITE_DONE;
}

bool Database::addTask(const std::string& clientId, const std::string& source, 
                      const std::string& dest, const std::string& options) {
    const char* sql = "INSERT INTO tasks (client_id, source_path, dest_path, options, status) VALUES (?, ?, ?, ?, 'pending')";
    sqlite3_stmt* stmt;
    
    int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) return false;
    
    sqlite3_bind_text(stmt, 1, clientId.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, source.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, dest.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, options.c_str(), -1, SQLITE_STATIC);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    return rc == SQLITE_DONE;
}

bool Database::addLog(const std::string& clientId, const std::string& message, 
                     const std::string& level) {
    const char* sql = "INSERT INTO logs (client_id, message, level) VALUES (?, ?, ?)";
    sqlite3_stmt* stmt;
    
    int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) return false;
    
    sqlite3_bind_text(stmt, 1, clientId.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, message.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, level.c_str(), -1, SQLITE_STATIC);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    return rc == SQLITE_DONE;
}