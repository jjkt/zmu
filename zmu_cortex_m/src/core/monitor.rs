//!
//! Cortex core register operations
//!

use crate::Processor;

///
/// Memory monitoring for atomic instructions (STREX, LDREX, ...)
///
pub trait Monitor {
    ///
    /// check if there has not been changes to given `address` with given bit `size` since
    /// last time monitors were set.
    ///
    /// Return
    ///  true if monitor pass (no changes to the given area), false otherwise.
    ///
    fn exclusive_monitors_pass(&mut self, address: u32, size: usize) -> bool;

    ///
    /// sets a monitor for load exclusive operation
    ///
    fn set_exclusive_monitors(&mut self, address: u32, size: usize);

    ///
    /// returns the local monitor to the open access state
    ///
    fn clear_exclusive_local(&mut self);
}

impl Monitor for Processor {
    fn exclusive_monitors_pass(&mut self, _address: u32, _size: usize) -> bool {
        let passed = self.exclusive_local;
        self.exclusive_local = false;
        passed
    }

    fn set_exclusive_monitors(&mut self, _address: u32, _size: usize) {
        self.exclusive_local = true;
    }

    fn clear_exclusive_local(&mut self) {
        self.exclusive_local = false;
    }
}
