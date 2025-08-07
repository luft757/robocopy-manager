const express = require('express');
const sqlite3 = require('sqlite3').verbose();
const path = require('path');

const app = express();
const port = 3000;

// Middleware
app.use(express.json());
app.use(express.static('public'));

// Database connection
const dbPath = path.join(__dirname, '..', 'robocopy.db');
const db = new sqlite3.Database(dbPath);

// Enable CORS for development
app.use((req, res, next) => {
    res.header('Access-Control-Allow-Origin', '*');
    res.header('Access-Control-Allow-Methods', 'GET, POST, PUT, DELETE');
    res.header('Access-Control-Allow-Headers', 'Content-Type');
    next();
});

// Routes
app.get('/', (req, res) => {
    res.sendFile(path.join(__dirname, 'public', 'index.html'));
});

app.get('/api/clients', (req, res) => {
    db.all("SELECT * FROM clients ORDER BY last_seen DESC", [], (err, rows) => {
        if (err) {
            res.status(500).json({error: err.message});
            return;
        }
        res.json({clients: rows});
    });
});

app.get('/api/tasks', (req, res) => {
    db.all("SELECT * FROM tasks ORDER BY created_at DESC", [], (err, rows) => {
        if (err) {
            res.status(500).json({error: err.message});
            return;
        }
        res.json({tasks: rows});
    });
});

app.get('/api/logs/:clientId?', (req, res) => {
    const clientId = req.params.clientId;
    let query = "SELECT * FROM logs ORDER BY timestamp DESC LIMIT 100";
    let params = [];
    
    if (clientId) {
        query = "SELECT * FROM logs WHERE client_id = ? ORDER BY timestamp DESC LIMIT 100";
        params = [clientId];
    }
    
    db.all(query, params, (err, rows) => {
        if (err) {
            res.status(500).json({error: err.message});
            return;
        }
        res.json({logs: rows});
    });
});

app.post('/api/tasks', (req, res) => {
    const { clientId, sourcePath, destPath, options, schedule } = req.body;
    
    const stmt = db.prepare("INSERT INTO tasks (client_id, source_path, dest_path, options, schedule, status) VALUES (?, ?, ?, ?, ?, 'pending')");
    stmt.run([clientId, sourcePath, destPath, options, schedule], function(err) {
        if (err) {
            res.status(500).json({error: err.message});
            return;
        }
        res.json({id: this.lastID, message: 'Task created successfully'});
    });
    stmt.finalize();
});

app.listen(port, '0.0.0.0', () => {
    console.log(`Web UI server running at http://localhost:${port}`);
});