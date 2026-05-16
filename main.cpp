#include "BST.h"
#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <random>
#include <chrono>
#include <cassert>

bool isSorted(const BinarySearchTree& bst) {
    if (bst.size() == 0) return true;
    
    std::vector<Key> keys;
    for (auto it = bst.cbegin(); it != bst.cend(); ++it) {
        keys.push_back(it->first);
    }
    
    for (size_t i = 1; i < keys.size(); ++i) {
        if (keys[i-1] >= keys[i]) return false;
    }
    return true;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   СУПЕР-СЛОЖНЫЙ ТЕСТ BST" << std::endl;
    std::cout << "========================================" << std::endl;
    
    // ========== ТЕСТ 1: ВСТАВКА СЛУЧАЙНЫХ ЭЛЕМЕНТОВ ==========
    std::cout << "\n[TEST 1] Вставка случайных элементов..." << std::endl;
    
    BinarySearchTree bst1;
    std::set<Key> uniqueKeys;
    std::vector<Key> allInsertedKeys;
    
    std::mt19937 rng(42);
    std::uniform_int_distribution<Key> dist(1, 20000);
    
    // Вставляем 5000 уникальных ключей
    for (int i = 0; i < 5000; ++i) {
        Key key;
        do {
            key = dist(rng);
        } while (uniqueKeys.count(key) > 0);
        
        uniqueKeys.insert(key);
        allInsertedKeys.push_back(key);
        bst1.insert(key, static_cast<double>(key));
    }
    
    std::cout << "   Размер дерева: " << bst1.size() << " (ожидается: " << uniqueKeys.size() << ")" << std::endl;
    assert(bst1.size() == uniqueKeys.size());
    
    // ========== ТЕСТ 2: ПРОВЕРКА УПОРЯДОЧЕННОСТИ ==========
    std::cout << "\n[TEST 2] Проверка упорядоченности..." << std::endl;
    assert(isSorted(bst1));
    std::cout << "   Дерево упорядочено корректно!" << std::endl;
    
    // ========== ТЕСТ 3: ПОИСК ВСЕХ ЭЛЕМЕНТОВ ==========
    std::cout << "\n[TEST 3] Поиск всех элементов..." << std::endl;
    int foundCount = 0;
    for (Key k : uniqueKeys) {
        auto it = bst1.find(k);
        if (it != bst1.end()) {
            foundCount++;
            assert(it->first == k);
        }
    }
    std::cout << "   Найдено: " << foundCount << " из " << uniqueKeys.size() << std::endl;
    assert(static_cast<size_t>(foundCount) == uniqueKeys.size());
    
    // ========== ТЕСТ 4: ПОИСК НЕСУЩЕСТВУЮЩИХ ЭЛЕМЕНТОВ ==========
    std::cout << "\n[TEST 4] Поиск несуществующих элементов..." << std::endl;
    std::vector<Key> missingKeys = {1000001, 1000002, 1000003};
    int missingFound = 0;
    for (Key k : missingKeys) {
        if (bst1.find(k) != bst1.end()) missingFound++;
    }
    std::cout << "   Несуществующих элементов найдено: " << missingFound << " (ожидается: 0)" << std::endl;
    assert(missingFound == 0);
    
    // ========== ТЕСТ 5: MIN И MAX ==========
    std::cout << "\n[TEST 5] Min и Max..." << std::endl;
    Key expectedMin = *uniqueKeys.begin();
    Key expectedMax = *uniqueKeys.rbegin();
    std::cout << "   Min: " << bst1.min()->first << " (ожидается: " << expectedMin << ")" << std::endl;
    std::cout << "   Max: " << bst1.max()->first << " (ожидается: " << expectedMax << ")" << std::endl;
    assert(bst1.min()->first == expectedMin);
    assert(bst1.max()->first == expectedMax);
    
    // ========== ТЕСТ 6: ITERATOR ОБХОД ==========
    std::cout << "\n[TEST 6] Проверка iterator обхода..." << std::endl;
    std::vector<Key> treeKeys;
    for (auto it = bst1.begin(); it != bst1.end(); ++it) {
        treeKeys.push_back(it->first);
    }
    
    std::vector<Key> sortedKeys(uniqueKeys.begin(), uniqueKeys.end());
    assert(treeKeys == sortedKeys);
    std::cout << "   Iterator обход корректен!" << std::endl;
    
    // ========== ТЕСТ 7: CONST_ITERATOR ==========
    std::cout << "\n[TEST 7] Проверка const_iterator..." << std::endl;
    const BinarySearchTree& constBst = bst1;
    std::vector<Key> constTreeKeys;
    for (auto it = constBst.cbegin(); it != constBst.cend(); ++it) {
        constTreeKeys.push_back(it->first);
    }
    assert(constTreeKeys == sortedKeys);
    std::cout << "   const_iterator обход корректен!" << std::endl;
    
    // ========== ТЕСТ 8: КОПИРОВАНИЕ ==========
    std::cout << "\n[TEST 8] Копирование дерева..." << std::endl;
    BinarySearchTree bstCopy;
    bstCopy = bst1;
    assert(bstCopy.size() == bst1.size());
    assert(isSorted(bstCopy));
    std::cout << "   Копирование корректно!" << std::endl;
    
    // ========== ТЕСТ 9: ПЕРЕМЕЩЕНИЕ ==========
    std::cout << "\n[TEST 9] Перемещение дерева..." << std::endl;
    BinarySearchTree bstMoved(std::move(bstCopy));
    assert(bstMoved.size() == bst1.size());
    assert(bstCopy.size() == 0);
    std::cout << "   Перемещение корректно!" << std::endl;
    
    // ========== ТЕСТ 10: УДАЛЕНИЕ ==========
    std::cout << "\n[TEST 10] Удаление элементов..." << std::endl;
    
    BinarySearchTree bst2;
    bst2.insert(50, 5.0);
    bst2.insert(30, 3.0);
    bst2.insert(70, 7.0);
    bst2.insert(20, 2.0);
    bst2.insert(40, 4.0);
    bst2.insert(60, 6.0);
    bst2.insert(80, 8.0);
    bst2.insert(10, 1.0);
    bst2.insert(90, 9.0);
    
    std::cout << "   Исходный размер: " << bst2.size() << std::endl;
    
    bst2.erase(50);
    std::cout << "   После удаления 50: " << bst2.size() << std::endl;
    assert(bst2.find(50) == bst2.end());
    assert(isSorted(bst2));
    
    bst2.erase(10);
    std::cout << "   После удаления 10: " << bst2.size() << std::endl;
    assert(bst2.find(10) == bst2.end());
    assert(isSorted(bst2));
    
    bst2.erase(70);
    std::cout << "   После удаления 70: " << bst2.size() << std::endl;
    assert(bst2.find(70) == bst2.end());
    assert(isSorted(bst2));
    
    bst2.erase(30);
    std::cout << "   После удаления 30: " << bst2.size() << std::endl;
    assert(bst2.find(30) == bst2.end());
    assert(isSorted(bst2));
    
    // ========== ТЕСТ 11: MIN/MAX С ПОРОГОМ ==========
    std::cout << "\n[TEST 11] min(key) и max(key)..." << std::endl;
    BinarySearchTree bst3;
    for (int i = 10; i <= 90; i += 10) {
        bst3.insert(i, i * 1.0);
    }
    
    auto minGe35 = bst3.min(35);
    auto maxLe35 = bst3.max(35);
    std::cout << "   min >= 35: " << minGe35->first << std::endl;
    std::cout << "   max <= 35: " << maxLe35->first << std::endl;
    
    // ========== ТЕСТ 12: EQUAL RANGE ==========
    std::cout << "\n[TEST 12] equalRange..." << std::endl;
    BinarySearchTree bst4;
    bst4.insert(10, 1.0);
    bst4.insert(20, 2.0);
    bst4.insert(30, 3.0);
    
    auto range = bst4.equalRange(20);
    int count20 = 0;
    for (auto it = range.first; it != range.second; ++it) {
        count20++;
        assert(it->first == 20);
    }
    std::cout << "   equalRange(20) содержит " << count20 << " элементов" << std::endl;
    
    auto rangeEmpty = bst4.equalRange(25);
    assert(rangeEmpty.first == rangeEmpty.second);
    std::cout << "   equalRange(25) пуст (OK)" << std::endl;
    
    // ========== ТЕСТ 13: ОБНОВЛЕНИЕ ЗНАЧЕНИЯ ==========
    std::cout << "\n[TEST 13] Обновление значения..." << std::endl;
    bst4.insert(20, 999.0);
    auto it20 = bst4.find(20);
    assert(it20->second == 999.0);
    std::cout << "   Значение ключа 20 обновлено на 999!" << std::endl;
    
    // ========== ТЕСТ 14: ПРОИЗВОДИТЕЛЬНОСТЬ ==========
    std::cout << "\n[TEST 14] Тест производительности (50000 операций)..." << std::endl;
    BinarySearchTree bstPerf;
    auto start = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < 50000; ++i) {
        bstPerf.insert(i, i * 1.0);
    }
    
    for (int i = 0; i < 50000; ++i) {
        auto it = bstPerf.find(i);
        assert(it != bstPerf.end());
    }
    
    for (int i = 0; i < 50000; ++i) {
        bstPerf.erase(i);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "   Время выполнения: " << duration.count() << " ms" << std::endl;
    assert(bstPerf.size() == 0);
    
    // ========== ТЕСТ 15: ВЫВОД ДЕРЕВА ==========
    std::cout << "\n[TEST 15] Вывод дерева..." << std::endl;
    BinarySearchTree bst5;
    bst5.insert(50, 5.0);
    bst5.insert(30, 3.0);
    bst5.insert(70, 7.0);
    std::cout << "   Дерево: ";
    bst5.output_tree();
    std::cout << "   Вывод выполнен!" << std::endl;
    
    // ========== ТЕСТ 16: ПУСТОЕ ДЕРЕВО ==========
    std::cout << "\n[TEST 16] Пустое дерево..." << std::endl;
    BinarySearchTree bstEmpty;
    assert(bstEmpty.size() == 0);
    assert(bstEmpty.begin() == bstEmpty.end());
    assert(bstEmpty.cbegin() == bstEmpty.cend());
    std::cout << "   Пустое дерево корректно!" << std::endl;
    
    // ========== ИТОГ ==========
    std::cout << "\n========================================" << std::endl;
    std::cout << "   ВСЕ ТЕСТЫ ПРОЙДЕНЫ УСПЕШНО!" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}
