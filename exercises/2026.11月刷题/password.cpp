#include <iostream>
#include <vector>

using namespace std;

struct Train {
    int direction = -1;  // -1：未知，0：进入首都，1：离开首都
    bool stopped = false;
    vector<int> passengers;
};

struct Passenger {
    int train = 0;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int trainCount, passengerCount, operationCount;
    if (!(cin >> trainCount >> passengerCount >> operationCount)) {
        return 0;
    }

    vector<Train> trains(trainCount + 1);
    vector<Passenger> passengerInfo(passengerCount + 1);

    auto removePassenger = [&](int passenger, int trainId) {
        vector<int>& list = trains[trainId].passengers;

        for (auto it = list.begin(); it != list.end(); ++it) {
            if (*it == passenger) {
                list.erase(it);
                break;
            }
        }
    };

    auto movePassenger = [&](int passenger, int destination) {
        int source = passengerInfo[passenger].train;

        if (source == destination) {
            return;
        }

        if (source != 0) {
            removePassenger(passenger, source);
        }

        passengerInfo[passenger].train = destination;
        trains[destination].passengers.push_back(passenger);
    };

    auto transportedCount = [&](int trainId) -> long long {
        if (trains[trainId].stopped) {
            return 0;
        }
        return static_cast<long long>(trains[trainId].passengers.size());
    };

    while (operationCount--) {
        int type;
        cin >> type;

        if (type == 1) {
            int r, s, t, u;
            cin >> r >> s >> t >> u;

            for (int passenger = s; passenger <= t; ++passenger) {
                movePassenger(passenger, r);
            }

            trains[r].direction = u;
            trains[r].stopped = false;
        } else if (type == 2) {
            int left, right, target;
            cin >> left >> right >> target;

            // 空车默认从首都出发
            if (trains[target].passengers.empty() &&
                trains[target].direction == -1) {
                trains[target].direction = 1;
            }

            for (int trainId = left; trainId <= right; ++trainId) {
                if (trainId == target) {
                    continue;
                }

                // 方向不同，无法转运
                if (trains[trainId].direction != trains[target].direction) {
                    continue;
                }

                vector<int> moving = trains[trainId].passengers;

                for (int passenger : moving) {
                    movePassenger(passenger, target);
                }
            }

            // 原区间的火车暂停，旅客不再计入成功运输人数
            for (int trainId = left; trainId <= right; ++trainId) {
                if (trainId != target) {
                    trains[trainId].stopped = true;
                }
            }

            trains[target].stopped = false;
        } else if (type == 3) {
            int left, right, target;
            cin >> left >> right >> target;

            bool targetWasEmpty = trains[target].passengers.empty();

            for (int passenger = left; passenger <= right; ++passenger) {
                movePassenger(passenger, target);
            }

            if (targetWasEmpty) {
                trains[target].direction = 1;
            }

            trains[target].stopped = false;
        } else if (type == 4) {
            int trainId;
            cin >> trainId;

            long long answer = 0;

            if (trainId != 0) {
                answer = transportedCount(trainId);
            } else {
                for (int id = 1; id <= trainCount; ++id) {
                    if (!trains[id].stopped &&
                        trains[id].direction == 1) {
                        answer += transportedCount(id);
                    }
                }
            }

            cout << answer << '\n';
        } else if (type == 5) {
            long long bestCount = 0;
            int bestTrain = 0;

            // 从小到大枚举，人数相同时自然保留最小编号
            for (int id = 1; id <= trainCount; ++id) {
                long long count = transportedCount(id);

                if (count > bestCount) {
                    bestCount = count;
                    bestTrain = id;
                }
            }

            cout << bestTrain << '\n';
        }
    }

    return 0;
}