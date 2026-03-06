#ifndef IOBSERVER_H
#define IOBSERVER_H

#pragma once

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void update() = 0;
};

#endif // IOBSERVER_H
