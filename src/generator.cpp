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

void Generator::writeOutputQWORD(const std::string& base, int offset)
{
    std::stringstream ss;
    ss << "QWORD [" << base;

    if (offset >= 0)
        ss << " + " << offset;
    else if (offset < 0)
        ss << " - " << -offset;

    ss << "]";
    writeOutput(ss);
}

void Generator::writeOutputOperator(TokenType op)
{
    switch (op)
    {
        case TokenType::add:
            {
                writeOutput("\tadd rax, rbx\n");
            }
            break;
        case TokenType::sub:
            {
                writeOutput("\tsub rax, rbx\n");
            }
            break;
        case TokenType::mul:
            {
                writeOutput("\timul rax, rbx\n");
            }
            break;
        case TokenType::div:
            {
                writeOutput("\tcqo\n");
                writeOutput("tidiv rbx\n");
            }
            break;
        default:
            {
                std::cerr << "Unsupported binary operator\n" << std::endl;
                exit(EXIT_FAILURE);
            }
    }
}

int Generator::getStackSize() const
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
            gen->writeOutput("\tmov rax, " + exprIntLit->intLit.getValue().value() + '\n');
            gen->push("rax");
        }
        void operator()(const NodeExprIdent* exprIdent) const
        {
            if (!gen->hasVar(exprIdent->ident.getValue().value()))
            {
                std::cerr << "Undeclared identifier: " << exprIdent->ident.getValue().value() << std::endl;
                exit(EXIT_FAILURE);
            }
            auto var = gen->getVar(exprIdent->ident.getValue().value()).value();

            std::stringstream ss;
            ss  << "\tmov rax, ";
            gen->writeOutput(ss);
            gen->writeOutputQWORD("rsp", (gen->getStackSize() - 1 - var.stackLoc) * 8);
            gen->writeOutput("\n");

            gen->push("rax");
        }
        void operator()(const NodeBinExpr* binExpr) const
        {
            gen->genExpr(binExpr->lhs);

            gen->genExpr(binExpr->rhs);

            gen->pop("rbx");
            gen->pop("rax");

            gen->writeOutputOperator(binExpr->op);

            gen->push("rax");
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
            gen->pop("rdi");
            gen->writeOutput("\tmov rax, 60\n");
            gen->writeOutput("\tsyscall\n\n");
        }
        void operator()(const NodeStmtLet* stmtLet) const
        {
            if(gen->hasVar(stmtLet->identifier.getValue().value()))
            {
                std::cerr << "Identifier already used: " << stmtLet->identifier.getValue().value() << std::endl;
                exit(EXIT_FAILURE);
            }
            gen->push("0");

            gen->insertVar(
                stmtLet->identifier.getValue().value(), 
                Variable { gen->getStackSize() }
            );
            gen->genExpr(stmtLet->expr);

            gen->pop("rax");

            std::stringstream ss;
            ss  << "\tmov ";
            gen->writeOutput(ss);
            gen->writeOutputQWORD("rsp", (gen->getStackSize() - 1 - gen->getVar(stmtLet->identifier.getValue().value())->stackLoc) * 8);
            gen->writeOutput(", rax\n");
        }
    };

    StmtVisitor visitor { this };
    std::visit(visitor, stmt->var);
}

void Generator::genStart()
{
    writeOutput("bits 64\n");
    writeOutput("default rel\n\n");
    writeOutput("section .text\n");
    writeOutput("global _start\n\n");
    writeOutput("_start:\n");
}

void Generator::genExit()
{
    writeOutput("\tmov rax, 60\n");
    writeOutput("\tmov rdi, 0\n");
    writeOutput("\tsyscall\n\n");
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