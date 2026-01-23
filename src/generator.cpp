#include "generator.h"

void Generator::writeOutput(const char* str)
{
    output << str;
}

void Generator::writeOutput(const std::stringstream& ss)
{
    output << ss.str();
}

void Generator::writeOutput(const std::string& str)
{
    output << str;
}

size_t Generator::getStackSize() const
{
    return stackSize;
}

void Generator::genExpr(const NodeExpr* expr)
{
    struct ExprVisitor
    {
        Generator* gen;
        ExprVisitor(Generator* GEN) : gen(GEN) {}
        void operator()(const NodeExprIntLit* exprIntLit) const
        {
            std::string str {"\tmov rax, " + exprIntLit->intLit.getValue().value() + '\n'};
            gen->writeOutput(str);
            gen->push("rax");
        }
        void operator()(const NodeExprIdent* exprIdent) const
        {
            if (!gen->hasVar(exprIdent->ident.getValue().value()))
            {
                std::cerr << "Undeclared identifier: " << exprIdent->ident.getValue().value() << std::endl;
                exit(EXIT_FAILURE);
            }
            const auto var = gen->getVar(exprIdent->ident.getValue().value());
            std::stringstream offset;
            offset << "QWORD [rsp + " << (gen->getStackSize() - var.value().stackLoc - 1) * 8 << ']';
            gen->push(offset.str());
        }
        void operator()(const NodeBinExpr* binExpr) const
        {
            assert(false);
        }
    };

    ExprVisitor visitor { this };
    std::visit(visitor, expr->var);
}

void Generator::genStmt(const NodeStmt* stmt)
{
    struct StmtVisitor
    {
        Generator* gen;
        StmtVisitor(Generator* GEN) : gen(GEN) {}
        void operator()(const NodeStmtExit* stmtExit) const
        {
            gen->genExpr(stmtExit->expr);
            gen->writeOutput("\tmov rax, 60\n");
            gen->pop("rax");
            gen->writeOutput("\tsyscall\n");
        }
        void operator()(const NodeStmtLet* stmtLet) const
        {
            if(gen->hasVar(stmtLet->identifier.getValue().value()))
            {
                std::cerr << "Identifier already used: " << stmtLet->identifier.getValue().value() << std::endl;
                exit(EXIT_FAILURE);
            }
            gen->insertVar(stmtLet->identifier.getValue().value(), Variable { gen->getStackSize() });
            gen->genExpr(stmtLet->expr);
        }
    };

    StmtVisitor visitor { this };
    std::visit(visitor, stmt->var);
}

void Generator::genStart()
{
    writeOutput("global _start\n");
    writeOutput("start:\n");
}

void Generator::genExit()
{
    writeOutput("\tmov rax, 60\n");
    writeOutput("\tmov rdi, 0\n");
    writeOutput("\tsyscall\n");
}

const std::string Generator::genProg()
{
    genStart();
    
    for (const NodeStmt* stmt : prog->stmts)
    {
        genStmt(stmt);
    }
    
    genExit();
    
    return output.str();
}

void Generator::push(const std::string& reg)
{
    writeOutput("\tpush " + reg + '\n');
    stackSize++;
}

void Generator::pop(const std::string& reg)
{
    writeOutput("\tpop " + reg + '\n');
    stackSize--;
}

bool Generator::hasVar(const std::string& label) const
{
    return vars.find(label) != vars.end();
}

void Generator::insertVar(const std::string& label, const Variable& v)
{
    if (hasVar(label))
        return;

    vars.insert({label, v});
}

std::optional<Variable> Generator::getVar(const std::string& label) const
{
    auto it = vars.find(label);
    if (it == vars.end())
        return std::nullopt;

    return it->second;
}