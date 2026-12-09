#pragma once

struct Move{
     int pile_index = -1;
     int count = 0;
     bool operator==(const Move&) const = default;
};
