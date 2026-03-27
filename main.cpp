template<typename T>
T* unique(T* a, size_t& s) {
    if (s <= 1) return a + s;
    
    size_t dest_idx = 0;
    
    try {
        for (size_t i = 1; i < s; ++i) {
            // Требует: operator==
            if (!(a[dest_idx] == a[i])) {
                ++dest_idx;
                // Требует: operator= (копирующий или move)
                if (dest_idx != i) {
                    a[dest_idx] = std::move(a[i]);
                }
            }
        }
        s = dest_idx + 1;  // Обновляем размер
        return a + s;       // Возвращаем новый конец
    } catch (...) {
        // Базовая гарантия: s сохраняет количество валидных элементов
        s = dest_idx + 1;
        throw;
    }
}
// T() - конструктор по умолчанию (не должен выбрасывать исключения)
// T(const T&) - конструктор копирования (для создания элементов)
// operator==(const T&, const T&) - оператор сравнения
// operator=(T) - оператор присваивания (копирующий или перемещающий)
// ~T() - деструктор (НЕ должен выбрасывать исключения для базовой гарантии)
