#include "library_management/library.h"

namespace library_management {

Library::Library(CatalogService &catalog, CirculationService &circulation,
                 ReportService &reports, PersistenceService &persistence,
                 BookRepository &books, MemberRepository &members,
                 LoanRepository &loans)
    : catalog(catalog), circulation(circulation), reports(reports),
      persistence(persistence), bookRepository(books),
      memberRepository(members), loanRepository(loans) {}
OperationStatus Library::addBook(const Book &book)
{
    return catalog.addBook(book);
}
OperationStatus Library::editBook(const Book &book)
{
    return catalog.editBook(book);
}

OperationStatus Library::removeBook(const std::string &bookId){

    return catalog.removeBook(bookId);

}

bool Library::findBookById(
    const std::string &bookId,
    Book &output
) const
{
    return catalog.findBookById(bookId,output);
}

bool Library::findBookByIsbn(
    const std::string &isbn,
    Book &output
) const
{
   return catalog.findBookByIsbn(isbn, output);
}


   bool Library::findBooksByTitle(
    const std::string &title,
    Book *output,
    int capacity,
    int &resultCount
) const
{
    return catalog.findBooksByTitle(
        title, output, capacity, resultCount
    );
}

bool Library::findBooksByAuthor(
    const std::string &author,
    Book *output,
    int capacity,
    int &resultCount
) const
{
    return catalog.findBooksByAuthor(
        author, output, capacity, resultCount
    );
}

bool Library::findBooksByCategory(
    const std::string &category,
    Book *output,
    int capacity,
    int &resultCount
) const
{
    return catalog.findBooksByCategory(category,output,capacity,resultCount);
}

OperationStatus Library::addMember(const Member &member)
{
    return catalog.addMember(member);
}

OperationStatus Library::editMember(const Member &member)
{
    return catalog.editMember(member);
}
OperationStatus Library::removeMember(const std::string &memberId){
    return catalog.removeMember(memberId);
}

OperationStatus Library::borrowBook(const std::string &loanId,const std::string &bookId,const std::string &memberId,std::time_t borrowedAt, std::time_t dueAt){
    return circulation.borrowBook(loanId,bookId,memberId,borrowedAt,dueAt);
}

OperationStatus Library::returnBook(
    const std::string &loanId,
    std::time_t returnedAt
){
    return circulation.returnBook(loanId,returnedAt);
}

OperationStatus Library::reserveBook(
    const std::string &bookId,
    const std::string &memberId
){
    return circulation.reserveBook(bookId,memberId);
}

OperationStatus Library::cancelReservation(const std::string &bookId,const std::string &memberId){

    return circulation.cancelReservation(bookId,memberId);
}

bool Library::copyMemberHistory(
    const std::string &memberId,
    Loan *output,
    int capacity,
    int &copied
) const
{
    return circulation.copyMemberHistory(memberId,output,capacity,copied);
}

bool Library::copyOverdueLoans(
    std::time_t asOf,
    Loan *output,
    int capacity,
    int &copied
) const
{
    return circulation.copyOverdueLoans(asOf,output,capacity,copied);
}

bool Library::calculateFine(
    const std::string &loanId,
    std::time_t asOf,
    double dailyRate,
    double &fine
) const
{
    return circulation.calculateFine(loanId,asOf,dailyRate,fine);
}

bool Library::getInventory(InventoryReport &output) const
{
    return reports.getInventory(output);
}

bool Library::copyMostPopularBooks(
    PopularBookReport *output,
    int capacity,
    int &copied
) const
{
    return reports.copyMostPopularBooks(output,capacity,copied);
}

bool Library::save(const std::string &filePath) const {
  return persistence.save(filePath, bookRepository, memberRepository,
                          loanRepository);
}

bool Library::load(const std::string &filePath) {
  return persistence.load(filePath, bookRepository, memberRepository,
                          loanRepository);
}



}

                