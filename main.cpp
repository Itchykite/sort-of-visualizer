#include <raylib.h>
#include <vector>
#include <generator>
#include <utility>
#include <random>
#include <algorithm>
#include <functional>

void drawValues(const std::vector<int>& values, size_t a, size_t b);

std::generator<std::pair<size_t, size_t>> bubble_sort_generator(std::vector<int>& values);
std::generator<std::pair<size_t, size_t>> selection_sort_generator(std::vector<int>& values);
std::generator<std::pair<size_t, size_t>> insertion_sort_generator(std::vector<int>& values);
std::generator<std::pair<size_t, size_t>> merge_sort_generator(std::vector<int>& values, size_t left, size_t right);
std::generator<std::pair<size_t, size_t>> quick_sort_generator(std::vector<int>& values, size_t left, size_t right);
std::generator<std::pair<size_t, size_t>> heap_sort_generator(std::vector<int>& values);
std::generator<std::pair<size_t, size_t>> counting_sort_generator(std::vector<int>& values);
std::generator<std::pair<size_t, size_t>> radix_sort_generator(std::vector<int>& values);
std::generator<std::pair<size_t, size_t>> bucket_sort_generator(std::vector<int>& values);
std::generator<std::pair<size_t, size_t>> heapify(std::vector<int>& values, size_t n, size_t i);

struct Algo {
    const char* name;
    std::function<std::generator<std::pair<size_t, size_t>>(std::vector<int>&)> run;
};

void fillRandom(std::vector<int>& values, int maxH)
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(10, maxH - 10);

    for (auto& v : values)
        v = dis(gen);
}

int main()
{
    constexpr int screenWidth = 1920;
    constexpr int screenHeight = 1080;

    InitWindow(screenWidth, screenHeight, "Sort Visualizer");
    SetTargetFPS(120);

    std::vector<int> values(80);
    fillRandom(values, screenHeight);

    Algo bubble = {"Bubble Sort", [](auto& v) { return bubble_sort_generator(v); }};
    Algo selection = {"Selection Sort", [](auto& v) { return selection_sort_generator(v); }};
    Algo insertion = {"Insertion Sort", [](auto& v) { return insertion_sort_generator(v); }};
    Algo merge = {"Merge Sort", [](auto& v) { return merge_sort_generator(v, 0, v.size() - 1); }};
    Algo quick = {"Quick Sort", [](auto& v) { return quick_sort_generator(v, 0, v.size() - 1); }};
    Algo heap = {"Heap Sort", [](auto& v) { return heap_sort_generator(v); }};
    Algo counting = {"Counting Sort", [](auto& v) { return counting_sort_generator(v); }};
    Algo radix = {"Radix Sort", [](auto& v) { return radix_sort_generator(v); }};
    Algo bucket = {"Bucket Sort", [](auto& v) { return bucket_sort_generator(v); }};

    std::vector<Algo> algorithms = {bubble, selection, insertion, merge, quick, heap, counting, radix, bucket};

    size_t algo = 0;

    auto gen = algorithms[algo].run(values);
    auto it = gen.begin();

    size_t a = 0, b = 0;

    bool waiting = false;
    float timer = 0.0f;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        drawValues(values, a, b);
        DrawText(algorithms[algo].name, 20, 20, 20, DARKGRAY);

        if (!waiting)
        {
            if (it != gen.end())
            {
                auto [x, y] = *it;
                a = x;
                b = y;
                ++it;
            }
            else
            {
                waiting = true;
                timer = 2.0f;
            }
        }
        else
        {
            timer -= GetFrameTime();

            if (timer <= 0.0f)
            {
                algo = (algo + 1) % algorithms.size();

                fillRandom(values, screenHeight);

                gen = algorithms[algo].run(values);
                it = gen.begin();

                waiting = false;
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

void drawValues(const std::vector<int>& values, size_t a, size_t b)
{
    int position = 0;
    const int spacing = 24;

    for (size_t i = 0; i < values.size(); ++i)
    {
        Color color = RED;

        if (i == a || i == b)
            color = GREEN;

        DrawRectangle(position, GetScreenHeight() - values[i], 23, values[i], color);
        position += spacing;
    }
}

std::generator<std::pair<size_t, size_t>> bubble_sort_generator(std::vector<int>& values)
{
    for (size_t i = 0; i < values.size() - 1; ++i)
    {
        for (size_t j = 0; j < values.size() - i - 1; ++j)
        {
            if (values[j] > values[j + 1])
                std::swap(values[j], values[j + 1]);

            co_yield {j, j + 1};
        }
    }
}

std::generator<std::pair<size_t, size_t>> selection_sort_generator(std::vector<int>& values)
{
    for (size_t i = 0; i < values.size() - 1; ++i)
    {
        size_t min_index = i;

        for (size_t j = i + 1; j < values.size(); ++j)
        {
            if (values[j] < values[min_index])
                min_index = j;

            co_yield {i, j};
        }

        if (min_index != i)
            std::swap(values[i], values[min_index]);
    }
}

std::generator<std::pair<size_t, size_t>> insertion_sort_generator(std::vector<int>& values)
{
    for (size_t i = 1; i < values.size(); ++i)
    {
        int key = values[i];
        size_t j = i;

        while (j > 0 && values[j - 1] > key)
        {
            values[j] = values[j - 1];
            --j;
            co_yield {j, j - 1};
        }

        values[j] = key;
    }
}

std::generator<std::pair<size_t, size_t>> merge_sort_generator(std::vector<int>& values, size_t left, size_t right)
{
    if (left >= right)
        co_return;

    size_t mid = left + (right - left) / 2;

    for (auto step : merge_sort_generator(values, left, mid))
        co_yield step;

    for (auto step : merge_sort_generator(values, mid + 1, right))
        co_yield step;

    std::vector<int> temp(right - left + 1);

    size_t i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right)
    {
        size_t ai = i;
        size_t aj = j;

        if (values[i] < values[j])
            temp[k++] = values[i++];
        else
            temp[k++] = values[j++];

        co_yield {ai, aj};
    }

    while (i <= mid)
        temp[k++] = values[i++];

    while (j <= right)
        temp[k++] = values[j++];

    for (size_t m = 0; m < temp.size(); ++m)
    {
        values[left + m] = temp[m];
        co_yield {left + m, left + m};
    }
}

std::generator<std::pair<size_t, size_t>> quick_sort_generator(std::vector<int>& values, size_t left, size_t right)
{
    if (left >= right)
        co_return;

    int pivot = values[right];
    size_t i = left;

    for (size_t j = left; j < right; ++j)
    {
        if (values[j] < pivot)
        {
            std::swap(values[i], values[j]);
            co_yield {i, j};
            ++i;
        }
    }

    std::swap(values[i], values[right]);
    co_yield {i, right};

    for (auto step : quick_sort_generator(values, left, i > 0 ? i - 1 : 0))
        co_yield step;

    for (auto step : quick_sort_generator(values, i + 1, right))
        co_yield step;
}

std::generator<std::pair<size_t, size_t>> counting_sort_generator(std::vector<int>& values)
{
    int max_value = *std::max_element(values.begin(), values.end());
    std::vector<int> count(max_value + 1, 0);

    for (size_t i = 0; i < values.size(); ++i)
    {
        ++count[values[i]];
        co_yield {i, i};
    }

    size_t index = 0;

    for (size_t i = 0; i < count.size(); ++i)
    {
        while (count[i]-- > 0)
        {
            values[index++] = i;
            co_yield {index - 1, index - 1};
        }
    }
}

std::generator<std::pair<size_t, size_t>> radix_sort_generator(std::vector<int>& values)
{
    int max_value = *std::max_element(values.begin(), values.end());

    for (int exp = 1; max_value / exp > 0; exp *= 10)
    {
        std::vector<int> output(values.size());
        std::vector<int> count(10, 0);

        for (size_t i = 0; i < values.size(); ++i)
        {
            ++count[(values[i] / exp) % 10];
            co_yield {i, i};
        }

        for (size_t i = 1; i < count.size(); ++i)
            count[i] += count[i - 1];

        for (size_t i = values.size(); i > 0; --i)
        {
            output[--count[(values[i - 1] / exp) % 10]] = values[i - 1];
            co_yield {i - 1, i - 1};
        }

        for (size_t i = 0; i < values.size(); ++i)
        {
            values[i] = output[i];
            co_yield {i, i};
        }
    }
}

std::generator<std::pair<size_t, size_t>> bucket_sort_generator(std::vector<int>& values)
{
    int max_value = *std::max_element(values.begin(), values.end());
    std::vector<std::vector<int>> buckets(10);

    for (size_t i = 0; i < values.size(); ++i)
    {
        int bucket_index = (values[i] * 10) / (max_value + 1);
        buckets[bucket_index].push_back(values[i]);
        co_yield {i, i};
    }

    size_t index = 0;

    for (size_t i = 0; i < buckets.size(); ++i)
    {
        std::sort(buckets[i].begin(), buckets[i].end());

        for (size_t j = 0; j < buckets[i].size(); ++j)
        {
            values[index++] = buckets[i][j];
            co_yield {index - 1, index - 1};
        }
    }
}

std::generator<std::pair<size_t, size_t>> heap_sort_generator(std::vector<int>& values)
{
    size_t n = values.size();

    for (size_t i = n / 2; i-- > 0;)
        for (auto step : heapify(values, n, i))
            co_yield step;

    for (size_t i = n - 1; i > 0; --i)
    {
        std::swap(values[0], values[i]);
        co_yield {0, i};

        for (auto step : heapify(values, i, 0))
            co_yield step;
    }
}

std::generator<std::pair<size_t, size_t>> heapify(std::vector<int>& values, size_t n, size_t i)
{
    size_t largest = i;
    size_t left = 2 * i + 1;
    size_t right = 2 * i + 2;

    if (left < n && values[left] > values[largest])
        largest = left;

    if (right < n && values[right] > values[largest])
        largest = right;

    if (largest != i)
    {
        std::swap(values[i], values[largest]);
        co_yield {i, largest};

        for (auto step : heapify(values, n, largest))
            co_yield step;
    }
}
