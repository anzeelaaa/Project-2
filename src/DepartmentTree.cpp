
// Load departments from a file and report accepted/rejected records
bool DepartmentTree::loadFromFile(const string& filename) {
    ifstream inputFile(filename);

    int accepted = 0;
    int rejected = 0;

    if (!inputFile.is_open()) {
        cerr << "Error: Could no
// Load departments from a file and report accepted/rejected records
bool DepartmentTree::loadFromFile(const string& filename) {
    ifstream inputFile(filename);

    int accepted = 0;
    int rejected = 0;

    if (!inputFile.is_open()) {
        cerr << "Error: Could not open " << filename << ".\n";
        cout << "\nDepartment loading summary:\n";
        cout << "Accepted: 0\n";
        cout << "Rejected: 0\n";
        return false;
    }

    string line;
    int lineNumber = 0;

    while (getline(inputFile, line)) {
        lineNumber++;

        string cleanedLine = trim(line);

        // Ignore blank lines and comment lines
        if (cleanedLine.empty() || cleanedLine[0] == '#') {
            continue;
        }

        // Each record must contain exactly one separator
        size_t separator = line.find('|');

        if (separator == string::npos ||
            line.find('|', separator + 1) != string::npos) {
            cerr << filename << ":" << lineNumber
                 << ": Invalid record format.\n";
            rejected++;
            continue;
        }

        string departmentName =
            trim(line.substr(0, separator));

        string parentName =
            trim(line.substr(separator + 1));

        if (departmentName.empty() || parentName.empty()) {
            cerr << filename << ":" << lineNumber
                 << ": Department or parent name is empty.\n";
            rejected++;
            continue;
        }

        bool added = false;

        // The first accepted department must be the root
        if (root == nullptr) {
            if (toLowerCase(parentName) != "none") {
                cerr << filename << ":" << lineNumber
                     << ": First department must have NONE as parent.\n";
                rejected++;
                continue;
            }

            added = addDepartment(departmentName);
        }
        else {
            if (toLowerCase(parentName) == "none") {
                cerr << filename << ":" << lineNumber
                     << ": Only the root can have NONE as parent.\n";
                rejected++;
                continue;
            }

            added = addDepartment(departmentName, parentName);
        }

        if (added) {
            accepted++;
        }
        else {
            cerr << filename << ":" << lineNumber
                 << ": Department was not loaded.\n";
            rejected++;
        }
    }

    inputFile.close();

    cout << "\nDepartment loading summary:\n";
    cout << "Accepted: " << accepted << "\n";
    cout << "Rejected: " << rejected << "\n";

    return true;
}
t open " << filename << ".\n";
        cout << "\nDepartment loading summary:\n";
        cout << "Accepted: 0\n";
        cout << "Rejected: 0\n";
        return false;
    }

    string line;
    int lineNumber = 0;

    while (getline(inputFile, line)) {
        lineNumber++;

        string cleanedLine = trim(line);

        // Ignore blank lines and comment lines
        if (cleanedLine.empty() || cleanedLine[0] == '#') {
            continue;
        }

        // Each record must contain exactly one separator
        size_t separator = line.find('|');

        if (separator == string::npos ||
            line.find('|', separator + 1) != string::npos) {
            cerr << filename << ":" << lineNumber
                 << ": Invalid record format.\n";
            rejected++;
            continue;
        }

        string departmentName =
            trim(line.substr(0, separator));

        string parentName =
            trim(line.substr(separator + 1));

        if (departmentName.empty() || parentName.empty()) {
            cerr << filename << ":" << lineNumber
                 << ": Department or parent name is empty.\n";
            rejected++;
            continue;
        }

        bool added = false;

        // The first accepted department must be the root
        if (root == nullptr) {
            if (toLowerCase(parentName) != "none") {
                cerr << filename << ":" << lineNumber
                     << ": First department must have NONE as parent.\n";
                rejected++;
                continue;
            }

            added = addDepartment(departmentName);
        }
        else {
            if (toLowerCase(parentName) == "none") {
                cerr << filename << ":" << lineNumber
                     << ": Only the root can have NONE as parent.\n";
                rejected++;
                continue;
            }

            added = addDepartment(departmentName, parentName);
        }

        if (added) {
            accepted++;
        }
        else {
            cerr << filename << ":" << lineNumber
                 << ": Department was not loaded.\n";
            rejected++;
        }
    }

    inputFile.close();

    cout << "\nDepartment loading summary:\n"; 
    cout << "Accepted: " << accepted << "\n";
    cout << "Rejected: " << rejected << "\n";

    return true;
}
