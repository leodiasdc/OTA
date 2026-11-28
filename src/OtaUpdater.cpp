#include "OtaUpdater.hpp"

OtaUpdater::OtaUpdater(NetworkConnection& network, UpdateService& service)
    : network_(network), service_(service), state_(State::Idle) {}

bool OtaUpdater::begin() {
    if (state_ != State::Idle) {
        return state_ != State::Failed;
    }

    state_ = network_.begin() ? State::ConnectingNetwork : State::Failed;
    return state_ != State::Failed;
}

void OtaUpdater::handle() {
    switch (state_) {
        case State::ConnectingNetwork:
            if (network_.connected()) {
                state_ = service_.begin() ? State::Ready : State::Failed;
            }
            break;
        case State::Ready:
            service_.handle();
            break;
        case State::Idle:
        case State::Failed:
            break;
    }
}

OtaUpdater::State OtaUpdater::state() const {
    return state_;
}

bool OtaUpdater::ready() const {
    return state_ == State::Ready;
}
