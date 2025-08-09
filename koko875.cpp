#include <bits/stdc++.h>
using namespace std;

static long long computeHoursForSpeed(const vector<long long>& piles, long long speed) {
    long long totalHours = 0;
    for (long long pile : piles) {
        // ceil(pile / speed) without floating point
        totalHours += (pile + speed - 1) / speed;
        if (totalHours < 0) { // overflow guard (should not happen with 64-bit in constraints)
            return LLONG_MAX;
        }
    }
    return totalHours;
}

static long long minEatingSpeed(const vector<long long>& piles, long long H) {
    long long maxPile = 0;
    for (long long pile : piles) maxPile = max(maxPile, pile);

    long long low = 1;
    long long high = maxPile; // K cannot be larger than the largest pile for optimal answer

    while (low < high) {
        long long mid = low + (high - low) / 2;
        long long requiredHours = computeHoursForSpeed(piles, mid);
        if (requiredHours <= H) {
            high = mid; // feasible -> try smaller speed
        } else {
            low = mid + 1; // infeasible -> need more speed
        }
    }
    return low;
}

static void runSelfTests() {
    auto solve = [](initializer_list<long long> pilesInit, long long H) {
        vector<long long> piles(pilesInit);
        return minEatingSpeed(piles, H);
    };

    struct Test { vector<long long> piles; long long H; long long expected; };
    vector<Test> tests = {
        {{3, 6, 7, 11}, 8, 4},
        {{30, 11, 23, 4, 20}, 5, 30},
        {{30, 11, 23, 4, 20}, 6, 23},
        {{1}, 1, 1},
        {{1000000000LL}, 1, 1000000000LL},
        {{805306368LL, 805306368LL, 805306368LL}, 3, 805306368LL},
        {{9, 9, 9}, 3, 9},
        {{9, 9, 9}, 4, 7},
    };

    for (const auto& t : tests) {
        long long got = minEatingSpeed(const_cast<vector<long long>&>(t.piles), t.H);
        if (got != t.expected) {
            cerr << "Test failed. Expected=" << t.expected << " Got=" << got << "\n";
            exit(1);
        }
    }

    cout << "Self-tests passed. Example: [3,6,7,11], H=8 -> 4\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Input format:
    // n
    // p1 p2 ... pn
    // H
    // If no input is provided, the program runs self-tests.

    size_t n;
    if (!(cin >> n)) {
        runSelfTests();
        return 0;
    }

    vector<long long> piles(n);
    for (size_t i = 0; i < n; ++i) cin >> piles[i];

    long long H;
    if (!(cin >> H)) {
        cerr << "Missing H (hours) on input.\n";
        return 2;
    }

    long long answer = minEatingSpeed(piles, H);
    cout << answer << '\n';
    return 0;
}