#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

class ImageProcessor {
private:
    vector<unsigned char> image;
    int width, height, channels;
    string currentFilename;
    
public:
    // Загрузка изображения
    bool loadImage(const string& filename) {
        int w, h, c;
        unsigned char* data = stbi_load(filename.c_str(), &w, &h, &c, 0);
        
        if (!data) {
            cerr << "Ошибка: не удалось загрузить изображение " << filename << endl;
            return false;
        }
        
        // Очищаем старые данные
        image.clear();
        
        // Копируем новые данные
        width = w;
        height = h;
        channels = c;
        currentFilename = filename;
        
        image.assign(data, data + (width * height * channels));
        stbi_image_free(data);
        
        cout << "Изображение загружено: " << width << "x" << height 
             << ", каналов: " << channels << endl;
        return true;
    }
    
    // Эффект мозаики
    void applyMosaicEffect(int blockSize) {
        if (image.empty()) {
            cerr << "Ошибка: изображение не загружено!" << endl;
            return;
        }
        
        vector<unsigned char> result = image;
        
        for (int y = 0; y < height; y += blockSize) {
            for (int x = 0; x < width; x += blockSize) {
                // Вычисляем средний цвет блока
                int sumR = 0, sumG = 0, sumB = 0;
                int pixelCount = 0;
                
                for (int dy = 0; dy < blockSize && y + dy < height; ++dy) {
                    for (int dx = 0; dx < blockSize && x + dx < width; ++dx) {
                        int idx = ((y + dy) * width + (x + dx)) * channels;
                        sumR += image[idx];
                        sumG += image[idx + 1];
                        sumB += image[idx + 2];
                        pixelCount++;
                    }
                }
                
                int avgR = sumR / pixelCount;
                int avgG = sumG / pixelCount;
                int avgB = sumB / pixelCount;
                
                // Заполняем блок средним цветом
                for (int dy = 0; dy < blockSize && y + dy < height; ++dy) {
                    for (int dx = 0; dx < blockSize && x + dx < width; ++dx) {
                        int idx = ((y + dy) * width + (x + dx)) * channels;
                        result[idx] = avgR;
                        result[idx + 1] = avgG;
                        result[idx + 2] = avgB;
                        if (channels == 4) result[idx + 3] = image[idx + 3];
                    }
                }
            }
        }
        
        image = result;
        cout << "Эффект мозаики применён (размер блока: " << blockSize << "x" << blockSize << ")" << endl;
    }
    
    // Эффект инверсии цветов
    void applyInvert() {
        if (image.empty()) return;
        
        for (size_t i = 0; i < image.size(); i++) {
            image[i] = 255 - image[i];
        }
        cout << "Эффект инверсии применён" << endl;
    }
    
    // Эффект сепии
    void applySepia() {
        if (image.empty()) return;
        
        for (size_t i = 0; i < image.size(); i += channels) {
            int r = image[i];
            int g = image[i+1];
            int b = image[i+2];
            
            int newR = min(255, (int)(r * 0.393 + g * 0.769 + b * 0.189));
            int newG = min(255, (int)(r * 0.349 + g * 0.686 + b * 0.168));
            int newB = min(255, (int)(r * 0.272 + g * 0.534 + b * 0.131));
            
            image[i] = newR;
            image[i+1] = newG;
            image[i+2] = newB;
        }
        cout << "Эффект сепии применён" << endl;
    }
    
    // Сохранение изображения
    bool saveImage(const string& filename) {
        if (image.empty()) {
            cerr << "Ошибка: нет данных для сохранения!" << endl;
            return false;
        }
        
        if (stbi_write_png(filename.c_str(), width, height, channels, image.data(), width * channels)) {
            cout << "Изображение сохранено в файл: " << filename << endl;
            return true;
        } else {
            cerr << "Ошибка: не удалось сохранить изображение в " << filename << endl;
            return false;
        }
    }
    
    // Получение имени текущего файла
    string getCurrentFilename() const {
        return currentFilename;
    }
};

// Функция для очистки буфера ввода
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Функция для получения целого числа от пользователя
int getUserChoice(int min, int max) {
    int choice;
    while (true) {
        cin >> choice;
        if (cin.fail() || choice < min || choice > max) {
            cin.clear();
            clearInputBuffer();
            cout << "Ошибка! Введите число от " << min << " до " << max << ": ";
        } else {
            clearInputBuffer();
            return choice;
        }
    }
}

int main() {
    cout << "╔═══════════════════════════════════════╗" << endl;
    cout << "║   Обработчик изображений PNG         ║" << endl;
    cout << "╚═══════════════════════════════════════╝" << endl;
    cout << endl;
    
    ImageProcessor processor;
    
    // Запрашиваем имя файла
    string filename;
    cout << "Введите имя PNG файла: ";
    getline(cin, filename);
    
    // Загружаем изображение
    if (!processor.loadImage(filename)) {
        cout << "\n Не удалось загрузить изображение. Проверьте:" << endl;
        cout << "   - Существует ли файл " << filename << endl;
        cout << "   - Находится ли файл в той же папке, что и программа" << endl;
        cout << "   - Является ли файл корректным PNG изображением" << endl;
        
        cout << "\nНажмите Enter для выхода...";
        cin.get();
        return 1;
    }
    
    cout << endl;
    
    // Меню выбора эффекта
    cout << " Выберите эффект для применения:" << endl;
    cout << "   1. Мозаика" << endl;
    cout << "   2. Инверсия цветов" << endl;
    cout << "   3. Сепия" << endl;
    cout << "   4. Все эффекты (мозаика + инверсия + сепия)" << endl;
    cout << "Ваш выбор (1-4): ";
    
    int effect = getUserChoice(1, 4);
    
    // Применяем выбранный эффект
    cout << endl;
    cout << " Применяем эффект..." << endl;
    
    switch (effect) {
        case 1: {
            cout << "Введите размер блока для мозаики (например, 8, 16, 32): ";
            int blockSize;
            cin >> blockSize;
            clearInputBuffer();
            if (blockSize < 1) blockSize = 8;
            processor.applyMosaicEffect(blockSize);
            break;
        }
        case 2:
            processor.applyInvert();
            break;
        case 3:
            processor.applySepia();
            break;
        case 4:
            cout << "Применяем мозаику (размер блока 16)..." << endl;
            processor.applyMosaicEffect(16);
            processor.applyInvert();
            processor.applySepia();
            break;
    }
    
    cout << endl;
    
    // Формируем имя выходного файла
    string outputFilename;
    
    // Находим точку в исходном имени файла
    size_t dotPos = filename.find_last_of('.');
    if (dotPos != string::npos) {
        // Вставляем "_processed" перед расширением
        outputFilename = filename.substr(0, dotPos) + "_processed" + filename.substr(dotPos);
    } else {
        outputFilename = filename + "_processed.png";
    }
    
    // Спрашиваем пользователя о сохранении
    cout << " Сохранить обработанное изображение?" << endl;
    cout << "   Имя по умолчанию: " << outputFilename << endl;
    cout << "   Введите 'y' для сохранения, любая клавиша для отмены: ";
    
    char saveChoice;
    cin >> saveChoice;
    clearInputBuffer();
    
    if (saveChoice == 'y' || saveChoice == 'Y') {
        cout << "\n Введите имя для сохранения (или нажмите Enter для имени по умолчанию): ";
        string customName;
        getline(cin, customName);
        
        if (!customName.empty()) {
            outputFilename = customName;
            // Добавляем .png если не указано расширение
            if (outputFilename.find('.') == string::npos) {
                outputFilename += ".png";
            }
        }
        
        cout << endl;
        if (processor.saveImage(outputFilename)) {
            cout << "\n Готово! Обработанное изображение сохранено в: " << outputFilename << endl;
            
            // Показываем полный путь к файлу
            cout << "\n Полный путь: ";
            system("cd");  // Показывает текущую директорию (Windows)
            cout << outputFilename << endl;
        }
    } else {
        cout << "\n Сохранение отменено." << endl;
    }
    
    cout << "\nНажмите Enter для выхода...";
    cin.get();
    
    return 0;
}
