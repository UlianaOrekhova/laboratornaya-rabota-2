#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

class BloomFilter
{
private:
    vector<bool> bits;

    int hashOne(const string &key) const
    {
        unsigned long long hash = 0;
        for (int i = 0; i < (int)key.length(); i++)
            hash = (hash * 31 + (unsigned char)key[i]) % bits.size();
        return (int)hash;
    }

    int hashTwo(const string &key) const
    {
        unsigned long long hash = 0;
        for (int i = 0; i < (int)key.length(); i++)
            hash = (hash * 37 + (unsigned char)key[i] + 1) % bits.size();
        return (int)hash;
    }

    int hashThree(const string &key) const
    {
        unsigned long long hash = 5381;
        for (int i = 0; i < (int)key.length(); i++)
            hash = ((hash << 5) + hash) + (unsigned char)key[i];
        return (int)(hash % bits.size());
    }

public:
    BloomFilter(int size = 50021)
    {
        bits.assign(size, false);
    }

    void add(const string &key)
    {
        bits[hashOne(key)] = true;
        bits[hashTwo(key)] = true;
        bits[hashThree(key)] = true;
    }

    bool mightContain(const string &key) const
    {
        if (!bits[hashOne(key)])
            return false;
        if (!bits[hashTwo(key)])
            return false;
        if (!bits[hashThree(key)])
            return false;
        return true;
    }
};

class HashTable
{
private:
    vector<string> keys;
    vector<string> values;
    vector<bool> used;
    bool doubleHashing;
    long long probeCount;

    int hashOne(const string &key) const
    {
        unsigned long long hash = 0;
        for (int i = 0; i < (int)key.length(); i++)
            hash = (hash * 31 + (unsigned char)key[i]) % keys.size();
        return (int)hash;
    }

    int hashTwo(const string &key) const
    {
        unsigned long long hash = 0;
        for (int i = 0; i < (int)key.length(); i++)
            hash = (hash * 37 + (unsigned char)key[i] + 1) % (keys.size() - 1);
        return (int)hash + 1;
    }

    int getStep(const string &key) const
    {
        if (doubleHashing)
            return hashTwo(key);
        return 1;
    }

public:
    HashTable(int size, bool useDoubleHashing)
    {
        keys.resize(size);
        values.resize(size);
        used.assign(size, false);
        doubleHashing = useDoubleHashing;
        probeCount = 0;
    }

    bool insert(const string &key, const string &value)
    {
        int start = hashOne(key);
        int step = getStep(key);

        for (int i = 0; i < (int)keys.size(); i++)
        {
            int index = (start + i * step) % keys.size();
            probeCount++;

            if (!used[index])
            {
                keys[index] = key;
                values[index] = value;
                used[index] = true;
                return true;
            }

            if (keys[index] == key)
                return false;
        }

        return false;
    }

    bool contains(const string &key)
    {
        int start = hashOne(key);
        int step = getStep(key);

        for (int i = 0; i < (int)keys.size(); i++)
        {
            int index = (start + i * step) % keys.size();
            probeCount++;

            if (!used[index])
                return false;

            if (keys[index] == key)
                return true;
        }

        return false;
    }

    long long getProbeCount() const
    {
        return probeCount;
    }

    void resetProbeCount()
    {
        probeCount = 0;
    }
    
    bool find(const string &key, string &outValue)
	{
    	int start = hashOne(key);
    	int step = getStep(key);

    	for (int i = 0; i < (int)keys.size(); i++){
    	
        	int index = (start + i * step) % keys.size();
        	probeCount++;
	
        	if (!used[index])
        	    return false;
	
        	if (keys[index] == key)
        	{
        	    outValue = values[index];
        	    return true;
        	}
    	}
    	return false;
	}
};

class BloomHashTable
{
private:
    HashTable table;
    BloomFilter filter;
    long long rejectedByBloom;

public:
    BloomHashTable(int size, bool useDoubleHashing)
        : table(size, useDoubleHashing), filter(size * 5), rejectedByBloom(0)
    {
    }

    bool insert(const string &key, const string &value)
    {
        bool result = table.insert(key, value);
        if (result)
            filter.add(key);
        return result;
    }

    bool contains(const string &key)
    {
        if (!filter.mightContain(key))
        {
            rejectedByBloom++;
            return false;
        }

        return table.contains(key);
    }

    bool mightContain(const string &key) const
    {
        return filter.mightContain(key);
    }

    long long getProbeCount() const
    {
        return table.getProbeCount();
    }

    long long getRejectedCount() const
    {
        return rejectedByBloom;
    }
    bool find(const string &key, string &outValue)
	{
    	if (!filter.mightContain(key))
    	{
    	    rejectedByBloom++;
    	    return false;
    	}
    	return table.find(key, outValue);
	}
};

void testOneMethod(bool doubleHashing)
{
    const int tableSize = 10007;
    const int count = 4000;
    HashTable table(tableSize, doubleHashing);

    for (int i = 0; i < count; i++)
        table.insert("key_" + to_string(i), "");

    long long insertProbes = table.getProbeCount();
    table.resetProbeCount();

    for (int i = 0; i < count; i++)
        table.contains("key_" + to_string(i));

    for (int i = 0; i < count; i++)
        table.contains("missing_" + to_string(i));

    long long searchProbes = table.getProbeCount();

    if (doubleHashing)
        cout << "Двойное хеширование" << endl;
    else
        cout << "Линейное пробирование" << endl;

    cout << "Среднее число проб при вставке: "
         << fixed << setprecision(3)
         << (double)insertProbes / count << endl;
    cout << "Среднее число проб при поиске: "
         << (double)searchProbes / (count * 2) << endl;
}

void runExperiment()
{
    cout << "Проверка двух способов разрешения коллизий" << endl;
    testOneMethod(false);
    cout << endl;
    testOneMethod(true);

    BloomHashTable table(10007, false);
    const int count = 4000;

    for (int i = 0; i < count; i++)
        table.insert("key_" + to_string(i), "");

    int falsePositive = 0;
    for (int i = 0; i < count; i++)
    {
        string key = "missing_" + to_string(i);
        if (table.mightContain(key))
            falsePositive++;
        table.contains(key);
    }

    cout << endl;
    cout << "Фильтр Блума" << endl;
    cout << "Ложных срабатываний: " << falsePositive << " из " << count << endl;
    cout << "Поисков в таблице не потребовалось: "
         << table.getRejectedCount() << endl;
}

int main(int argc, char *argv[])
{
    if (argc > 1)
    {
        string argument = argv[1];
        if (argument == "--test")
        {
            runExperiment();
            return 0;
        }
    }

    bool doubleHashing = false;
    if (argc > 1)
    {
        string mode = argv[1];
        if (mode == "double")
            doubleHashing = true;
    }

    BloomHashTable table(10007, doubleHashing);
    string operation;

    while (cin >> operation)
    {
        if (operation == "EXIT")
            break;

        string key, value;
        if (operation == "ADD")
        {
            cin >> key >> value;
            if (table.insert(key, value))
                cout << "OK" << endl;
            else
                cout << "EXISTS OR TABLE IS FULL" << endl;
        }
        else if (operation == "FIND")
        {
            cin >> key;
            if (table.find(key,value))
                cout << "YES: "+value << endl;
            else
                cout << "NO" << endl;
        }
        else if (operation == "STATS")
        {
            cout << "Проб: " << table.getProbeCount() << endl;
            cout << "Поисков остановлено фильтром Блума: "
                 << table.getRejectedCount() << endl;
        }
        else
        {
            cout << "Unknown command" << endl;
        }
    }

    return 0;
}
