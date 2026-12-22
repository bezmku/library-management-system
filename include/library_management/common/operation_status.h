#ifndef LIBRARY_MANAGEMENT_COMMON_OPERATION_STATUS_H
#define LIBRARY_MANAGEMENT_COMMON_OPERATION_STATUS_H

namespace library_management {

// Shared outcome values for application operations and user-facing messages.
enum class OperationStatus {
  success,
  invalidInput,
  alreadyExists,
  notFound,
  unavailable,
  alreadyReturned,
  hasActiveLoans,
  reservationNotFound,
  capacityExceeded,
  storageError
};

} // namespace library_management

#endif