#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <chrono>
#include <fstream>
#include <functional>
#include <numeric>
#include <iomanip>

struct Meter {
    long long symbols = 0;
};

int compareStrings(const std::string& a, const std::string& b, Meter& meter, int start = 0) {
    int n = (int)a.size();
    int m = (int)b.size();
    int lim = std::min(n, m);

    for (int i = start; i < lim; i++) {
        meter.symbols++;
        if (a[i] < b[i]) {
            return -1;
        }
        if (a[i] > b[i]) {
            return 1;
        }
    }

    if (n < m) {
        return -1;
    }
    if (n > m) {
        return 1;
    }
    return 0;
}

int keyAt(const std::string& s, int d) {
    if (d >= (int)s.size()) {
        return 0;
    }
    return (unsigned char)s[d] + 1;
}

int keyAtMeasured(const std::string& s, int d, Meter& meter) {
    meter.symbols++;
    if (d >= (int)s.size()) {
        return 0;
    }
    return (unsigned char)s[d] + 1;
}

int compareKeys(int a, int b, Meter& meter) {
    meter.symbols++;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void quickSortRec(std::vector<std::string>& arr, int left, int right, Meter& meter) {
    int i = left;
    int j = right;
    std::string pivot = arr[left + (right - left) / 2];

    while (i <= j) {
        while (compareStrings(arr[i], pivot, meter) < 0) {
            i++;
        }
        while (compareStrings(arr[j], pivot, meter) > 0) {
            j--;
        }
        if (i <= j) {
            std::swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }

    if (left < j) {
        quickSortRec(arr, left, j, meter);
    }
    if (i < right) {
        quickSortRec(arr, i, right, meter);
    }
}

void quickSortDefault(std::vector<std::string>& arr, Meter& meter) {
    if (!arr.empty()) {
        quickSortRec(arr, 0, (int)arr.size() - 1, meter);
    }
}

void mergeSortRec(std::vector<std::string>& arr, std::vector<std::string>& temp, int left, int right, Meter& meter) {
    if (right - left <= 1) {
        return;
    }

    int mid = (left + right) / 2;
    mergeSortRec(arr, temp, left, mid, meter);
    mergeSortRec(arr, temp, mid, right, meter);

    int i = left;
    int j = mid;
    int p = left;

    while (i < mid && j < right) {
        if (compareStrings(arr[i], arr[j], meter) <= 0) {
            temp[p++] = arr[i++];
        } else {
            temp[p++] = arr[j++];
        }
    }

    while (i < mid) {
        temp[p++] = arr[i++];
    }
    while (j < right) {
        temp[p++] = arr[j++];
    }
    for (int t = left; t < right; t++) {
        arr[t] = temp[t];
    }
}

void mergeSortDefault(std::vector<std::string>& arr, Meter& meter) {
    std::vector<std::string> temp(arr.size());
    mergeSortRec(arr, temp, 0, (int)arr.size(), meter);
}

void ternaryQuickSortRec(std::vector<std::string>& arr, int left, int right, int d, Meter& meter) {
    if (left >= right) {
        return;
    }

    int lt = left;
    int gt = right;
    int i = left;
    int pivot = keyAt(arr[left + (right - left) / 2], d);

    while (i <= gt) {
        int cur = keyAt(arr[i], d);
        int res = compareKeys(cur, pivot, meter);

        if (res < 0) {
            std::swap(arr[lt], arr[i]);
            lt++;
            i++;
        } else if (res > 0) {
            std::swap(arr[i], arr[gt]);
            gt--;
        } else {
            i++;
        }
    }

    ternaryQuickSortRec(arr, left, lt - 1, d, meter);
    if (pivot > 0) {
        ternaryQuickSortRec(arr, lt, gt, d + 1, meter);
    }
    ternaryQuickSortRec(arr, gt + 1, right, d, meter);
}

void ternaryStringQuickSort(std::vector<std::string>& arr, Meter& meter) {
    if (!arr.empty()) {
        ternaryQuickSortRec(arr, 0, (int)arr.size() - 1, 0, meter);
    }
}

class LcpComparator {
private:
    const std::vector<std::string>& source;
    int n;
    std::vector<short> lcp;
    std::vector<signed char> state;
    Meter& meter;

    int getPos(int i, int j) const {
        return i * n + j;
    }

public:
    LcpComparator(const std::vector<std::string>& strings, Meter& usedMeter)
        : source(strings), n((int)strings.size()), lcp(n * n, -1), state(n * n, 0), meter(usedMeter) {}

    int compare(int x, int y) {
        if (x == y) {
            return 0;
        }

        int pos = getPos(x, y);
        signed char saved = state[pos];

        if (saved != 0) {
            if (saved == 2) {
                return 0;
            }
            return saved;
        }

        const std::string& a = source[x];
        const std::string& b = source[y];
        int start = 0;

        if (lcp[pos] >= 0) {
            start = lcp[pos];
        }

        int lim = std::min((int)a.size(), (int)b.size());
        int i = start;

        while (i < lim) {
            meter.symbols++;
            if (a[i] < b[i]) {
                lcp[pos] = i;
                lcp[getPos(y, x)] = i;
                state[pos] = -1;
                state[getPos(y, x)] = 1;
                return -1;
            }
            if (a[i] > b[i]) {
                lcp[pos] = i;
                lcp[getPos(y, x)] = i;
                state[pos] = 1;
                state[getPos(y, x)] = -1;
                return 1;
            }
            i++;
        }

        int res = 0;
        if (a.size() < b.size()) {
            res = -1;
        } else if (a.size() > b.size()) {
            res = 1;
        }

        lcp[pos] = i;
        lcp[getPos(y, x)] = i;

        if (res < 0) {
            state[pos] = -1;
            state[getPos(y, x)] = 1;
        } else if (res > 0) {
            state[pos] = 1;
            state[getPos(y, x)] = -1;
        } else {
            state[pos] = 2;
            state[getPos(y, x)] = 2;
        }

        return res;
    }
};

void lcpMergeSortRec(std::vector<int>& ids, std::vector<int>& temp, int left, int right, LcpComparator& cmp) {
    if (right - left <= 1) {
        return;
    }

    int mid = (left + right) / 2;
    lcpMergeSortRec(ids, temp, left, mid, cmp);
    lcpMergeSortRec(ids, temp, mid, right, cmp);

    int i = left;
    int j = mid;
    int p = left;

    while (i < mid && j < right) {
        if (cmp.compare(ids[i], ids[j]) <= 0) {
            temp[p++] = ids[i++];
        } else {
            temp[p++] = ids[j++];
        }
    }

    while (i < mid) {
        temp[p++] = ids[i++];
    }
    while (j < right) {
        temp[p++] = ids[j++];
    }
    for (int t = left; t < right; t++) {
        ids[t] = temp[t];
    }
}

void lcpMergeSort(std::vector<std::string>& arr, Meter& meter) {
    std::vector<std::string> original = arr;
    std::vector<int> ids(arr.size());
    std::vector<int> temp(arr.size());
    std::iota(ids.begin(), ids.end(), 0);

    LcpComparator cmp(original, meter);
    lcpMergeSortRec(ids, temp, 0, (int)ids.size(), cmp);

    for (int i = 0; i < (int)arr.size(); i++) {
        arr[i] = original[ids[i]];
    }
}

void msdRadixSortRec(std::vector<std::string>& arr, std::vector<std::string>& temp, int left, int right, int d, Meter& meter, bool needSwitch) {
    if (right - left <= 1) {
        return;
    }

    const int alphabet = 129;

    if (needSwitch && right - left < alphabet) {
        ternaryQuickSortRec(arr, left, right - 1, d, meter);
        return;
    }

    std::vector<int> cnt(alphabet + 1, 0);

    for (int i = left; i < right; i++) {
        int c = keyAtMeasured(arr[i], d, meter);
        cnt[c + 1]++;
    }

    for (int i = 0; i < alphabet; i++) {
        cnt[i + 1] += cnt[i];
    }

    std::vector<int> start = cnt;

    for (int i = left; i < right; i++) {
        int c = keyAtMeasured(arr[i], d, meter);
        temp[cnt[c]++] = arr[i];
    }

    for (int i = left; i < right; i++) {
        arr[i] = temp[i - left];
    }

    for (int c = 1; c < alphabet; c++) {
        int l = left + start[c];
        int r = left + start[c + 1];
        if (r - l > 1) {
            msdRadixSortRec(arr, temp, l, r, d + 1, meter, needSwitch);
        }
    }
}

void msdRadixSort(std::vector<std::string>& arr, Meter& meter) {
    std::vector<std::string> temp(arr.size());
    msdRadixSortRec(arr, temp, 0, (int)arr.size(), 0, meter, false);
}

void msdRadixSortWithSwitch(std::vector<std::string>& arr, Meter& meter) {
    std::vector<std::string> temp(arr.size());
    msdRadixSortRec(arr, temp, 0, (int)arr.size(), 0, meter, true);
}

class StringGenerator {
private:
    std::mt19937 rng;
    std::string alphabet;

public:
    StringGenerator() {
        rng.seed(42);
        alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 !@#;%^&*()-";
    }

    std::string randomString() {
        std::uniform_int_distribution<int> lenDist(10, 200);
        std::uniform_int_distribution<int> charDist(0, (int)alphabet.size() - 1);

        int len = lenDist(rng);
        std::string s;
        s.reserve(len);

        for (int i = 0; i < len; i++) {
            s += alphabet[charDist(rng)];
        }

        return s;
    }

    std::vector<std::string> makeRandom(int n) {
        std::vector<std::string> arr;
        arr.reserve(n);
        for (int i = 0; i < n; i++) {
            arr.push_back(randomString());
        }
        return arr;
    }

    std::vector<std::string> makeSorted(int n) {
        std::vector<std::string> arr = makeRandom(n);
        std::sort(arr.begin(), arr.end());
        return arr;
    }

    std::vector<std::string> makeReversed(int n) {
        std::vector<std::string> arr = makeSorted(n);
        std::reverse(arr.begin(), arr.end());
        return arr;
    }

    std::vector<std::string> makeAlmostSorted(int n) {
        std::vector<std::string> arr = makeSorted(n);
        int swapsCount = std::max(1, n / 20);
        std::uniform_int_distribution<int> posDist(0, n - 1);

        for (int i = 0; i < swapsCount; i++) {
            int x = posDist(rng);
            int y = posDist(rng);
            std::swap(arr[x], arr[y]);
        }

        return arr;
    }

    std::vector<std::string> makePrefixCase(int n) {
        std::vector<std::string> arr;
        arr.reserve(n);
        std::uniform_int_distribution<int> groupDist(0, 4);
        std::uniform_int_distribution<int> tailLenDist(10, 80);
        std::uniform_int_distribution<int> charDist(0, (int)alphabet.size() - 1);
        std::vector<std::string> pref = {
            "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
            "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb",
            "abababababababababababababababababababab",
            "prefixprefixprefixprefixprefixprefix",
            "commoncommoncommoncommoncommon"
        };

        for (int i = 0; i < n; i++) {
            std::string s = pref[groupDist(rng)];
            int tail = tailLenDist(rng);
            for (int j = 0; j < tail; j++) {
                s += alphabet[charDist(rng)];
            }
            if ((int)s.size() > 200) {
                s.resize(200);
            }
            arr.push_back(s);
        }

        return arr;
    }
};

struct Result {
    double timeUs;
    long long symbols;
    bool ok;
};

class StringSortTester {
private:
    int repeats;

public:
    StringSortTester(int repeatsCount) {
        repeats = repeatsCount;
    }

    Result test(const std::vector<std::string>& source, const std::function<void(std::vector<std::string>&, Meter&)>& sorter) {
        double totalTime = 0.0;
        long long totalSymbols = 0;
        bool allOk = true;

        for (int i = 0; i < repeats; i++) {
            std::vector<std::string> arr = source;
            Meter meter;

            auto start = std::chrono::high_resolution_clock::now();
            sorter(arr, meter);
            auto finish = std::chrono::high_resolution_clock::now();

            double curTime = std::chrono::duration<double, std::micro>(finish - start).count();
            totalTime += curTime;
            totalSymbols += meter.symbols;
            allOk = allOk && std::is_sorted(arr.begin(), arr.end());
        }

        Result result;
        result.timeUs = totalTime / repeats;
        result.symbols = totalSymbols / repeats;
        result.ok = allOk;
        return result;
    }
};

std::vector<std::string> takeFirst(const std::vector<std::string>& arr, int n) {
    return std::vector<std::string>(arr.begin(), arr.begin() + n);
}

int main() {
    int maxN = 3000;
    int repeats = 3;

    StringGenerator generator;
    StringSortTester tester(repeats);

    std::vector<std::string> randomMax = generator.makeRandom(maxN);
    std::vector<std::string> sortedMax = randomMax;
    std::sort(sortedMax.begin(), sortedMax.end());
    std::vector<std::string> reversedMax = sortedMax;
    std::reverse(reversedMax.begin(), reversedMax.end());
    std::vector<std::string> almostMax = generator.makeAlmostSorted(maxN);
    std::vector<std::string> prefixMax = generator.makePrefixCase(maxN);

    std::vector<std::pair<std::string, std::vector<std::string>>> cases = {
        {"random", randomMax},
        {"sorted", sortedMax},
        {"reversed", reversedMax},
        {"almost_sorted", almostMax},
        {"common_prefix", prefixMax}
    };

    std::vector<std::pair<std::string, std::function<void(std::vector<std::string>&, Meter&)>>> algorithms = {
        {"quick_sort", quickSortDefault},
        {"merge_sort", mergeSortDefault},
        {"ternary_string_quick_sort", ternaryStringQuickSort},
        {"lcp_merge_sort", lcpMergeSort},
        {"msd_radix_sort", msdRadixSort},
        {"msd_radix_sort_with_switch", msdRadixSortWithSwitch}
    };

    std::ofstream out("results.csv");
    out << "case;size;algorithm;time_us;symbols;sorted\n";

    for (int n = 100; n <= maxN; n += 100) {
        for (auto& currentCase : cases) {
            std::vector<std::string> testData = takeFirst(currentCase.second, n);

            for (auto& algorithm : algorithms) {
                Result res = tester.test(testData, algorithm.second);
                out << currentCase.first << ";"
                    << n << ";"
                    << algorithm.first << ";"
                    << std::fixed << std::setprecision(2) << res.timeUs << ";"
                    << res.symbols << ";"
                    << (res.ok ? "yes" : "no") << "\n";

                std::cout << currentCase.first << " " << n << " " << algorithm.first << " done\n";
            }
        }
    }

    out.close();
    std::cout << "results.csv\n";

    return 0;
}
