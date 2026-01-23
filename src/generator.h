#ifndef GENERATOR_H
#define GENERATOR_H

#include <string>
#include <sstream>
#include <iostream>
#include <unordered_map>
#include <assert.h>

#include "node.h"
#include "variable.h"

class Generator
{
private:
    const NodeProg* prog;
    std::stringstream output;
    size_t stackSize { 0 };
    std::unordered_map<std::string, Variable> vars {};

    void push(const std::string& reg);

    void pop(const std::string& reg);
public:
    inline explicit Generator(NodeProg* PROG) : prog(std::move(PROG)) {}

    void genExpr(const NodeExpr* expr);

    void genStmt(const NodeStmt* stmt);

    void genStart();

    void genExit();

    const std::string genProg();

    void writeOutput(const char* str);

    void writeOutput(const std::stringstream& ss);

    void writeOutput(const std::string& str);

    bool hasVar(const std::string& label) const;

    void insertVar(const std::string& label, const Variable& v);

    std::optional<Variable> getVar(const std::string& label) const;

    size_t getStackSize() const;
};

#endif