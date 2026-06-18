#include "cell.h"

namespace Cells{

Status Cell::Shot() {
    if (is_shot_) {
        return ship_ ? ship_->GetStatus() : Status::INTACT;
    }
    is_shot_ = true;
    if (ship_) {
        return ship_->Shot();
    }
    return Status::INTACT;
}


}//namespace Cells