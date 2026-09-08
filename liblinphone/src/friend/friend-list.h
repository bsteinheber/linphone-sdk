/*
 * Copyright (c) 2010-2023 Belledonne Communications SARL.
 *
 * This file is part of Liblinphone
 * (see https://gitlab.linphone.org/BC/public/liblinphone).
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as
 * published by the Free Software Foundation, either version 3 of the
 * License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef _L_FRIEND_LIST_H_
#define _L_FRIEND_LIST_H_

#include "belle-sip/object++.hh"

#include "c-wrapper/c-wrapper.h"
#include "core/core-accessor.h"
#include "private_functions.h"

// =============================================================================

LINPHONE_BEGIN_NAMESPACE

class Account;
#if VCARD_ENABLED
class CardDAVContext;
#endif
class Event;
class Friend;
class FriendListCbs;
class MainDb;
class MainDbPrivate;
class PresenceModel;
class SalOp;
class Vcard;

class LINPHONE_PUBLIC FriendList : public bellesip::HybridObject<LinphoneFriendList, FriendList>,
                                   public UserDataAccessor,
                                   public CallbacksHolder<FriendListCbs>,
                                   public CoreAccessor {
public:
	FriendList(std::shared_ptr<Core> core);
	FriendList(const FriendList &other) = delete;
	virtual ~FriendList();
	void release();

	FriendList *clone() const override;

	// Friends
#if VCARD_ENABLED
	friend CardDAVContext;
#endif
	friend Friend;
	friend MainDb;
	friend MainDbPrivate;
	// TODO: To remove when possible
	friend void ::linphone_core_add_friend_list(LinphoneCore *lc, LinphoneFriendList *list);
	friend LinphoneFriend * ::linphone_core_find_friend_by_inc_subscribe(const LinphoneCore *lc,
	                                                                     LinphonePrivate::SalOp *op);
	friend LinphoneFriend * ::linphone_core_find_friend_by_out_subscribe(const LinphoneCore *lc,
	                                                                     LinphonePrivate::SalOp *op);
	friend LinphoneFriend * ::linphone_core_find_friend_by_phone_number(const LinphoneCore *lc,
	                                                                    const char *phoneNumber);
	friend void ::linphone_core_invalidate_friend_subscriptions(LinphoneCore *lc);
	friend void ::linphone_core_iterate(LinphoneCore *lc);
	friend void ::linphone_core_remove_friend_list(LinphoneCore *lc, LinphoneFriendList *list);
	friend const bctbx_list_t * ::linphone_friend_list_get_dirty_friends_to_update(const LinphoneFriendList *lfl);
	friend LinphoneEvent * ::linphone_friend_list_get_event(const LinphoneFriendList *list);
	friend int ::linphone_friend_list_get_expected_notification_version(const LinphoneFriendList *list);
	friend const bctbx_list_t * ::linphone_friend_list_get_friends(const LinphoneFriendList *list);
	friend const char * ::linphone_friend_list_get_revision(const LinphoneFriendList *lfl);
	friend long long ::linphone_friend_list_get_storage_id(const LinphoneFriendList *list);
	friend void ::linphone_friend_list_invalidate_friends_maps(LinphoneFriendList *list);
	friend void ::linphone_friend_list_notify_presence_received(LinphoneFriendList *list,
	                                                            LinphoneEvent *lev,
	                                                            const LinphoneContent *body);
	friend void ::linphone_friend_list_subscription_state_changed(LinphoneCore *lc,
	                                                              LinphoneEvent *lev,
	                                                              LinphoneSubscriptionState state);
	friend void ::linphone_friend_list_update_subscriptions(LinphoneFriendList *list);

	// Setters
	void setDisplayName(const std::string &displayName);
	void setRlsAddress(const std::shared_ptr<const Address> &rlsAddr);
	void setRlsUri(const std::string &rlsUri);
	void setSubscriptionBodyless(bool bodyless);
	void setType(LinphoneFriendListType type);
	void setUri(const std::string &uri);

	// Getters
	const std::string &getDisplayName() const;
	const std::list<std::shared_ptr<Friend>> &getFriends() const;
	const bctbx_list_t *getFriendsCList() const;
	const std::shared_ptr<Address> &getRlsAddress() const;
	const std::string &getRlsUri() const;
	LinphoneFriendListType getType() const;
	const std::string &getUri() const;
	const std::list<std::shared_ptr<Friend>> &getDirtyFriendsToUpdate() const;
	bool isSubscriptionBodyless() const;

	// Other
	LinphoneFriendListStatus addFriend(const std::shared_ptr<Friend> &lf);
	LinphoneFriendListStatus addLocalFriend(const std::shared_ptr<Friend> &lf);
	bool databaseStorageEnabled() const;
	/* This method enables database storage. If not enabled before, the friend list is immediately serialized to db.*/
	void enableDatabaseStorage(bool enable);
	/* This method is to temporarily disable database access, used when constructring the FriendList from the database,
	 * in order to avoid recursing into the database.*/
	void inhibitDatabaseStorage(bool inhibit);
	void enableSubscriptions(bool enabled);
	void exportFriendsAsVcard4File(const std::string &vcardFile) const;
	std::shared_ptr<Friend> findFriendByAddress(const std::shared_ptr<const Address> &address) const;
	std::shared_ptr<Friend> findFriendByPhoneNumber(const std::string &phoneNumber) const;
	std::shared_ptr<Friend> findFriendByRefKey(const std::string &refKey) const;
	std::shared_ptr<Friend> findFriendByUri(const std::string &uri) const;
	std::list<std::shared_ptr<Friend>> findFriendsByAddress(const std::shared_ptr<const Address> &address) const;
	std::list<std::shared_ptr<Friend>> findFriendsByUri(const std::string &uri) const;
	LinphoneStatus importFriendsFromVcard4Buffer(const std::string &vcardBuffer);
	LinphoneStatus importFriendsFromVcard4File(const std::string &vcardFile);
	void notifyPresence(const std::shared_ptr<PresenceModel> &model) const;
	LinphoneFriendListStatus removeFriend(const std::shared_ptr<Friend> &lf);
	void removeFriends();
	bool synchronizeFriendsWith(const std::list<std::shared_ptr<Friend>> &sourceFriends);
	bool subscriptionsEnabled() const;
	void synchronizeFriendsFromServer();
	void updateDirtyFriends();
	void updateRevision(const std::string &revision);

	// Sync conflict resolution (CardDAV PUT/DELETE got HTTP 412 Precondition Failed)
	void resolveSyncConflict(const std::shared_ptr<Friend> &f, bool useLocalVersion);
	bool hasPendingConflict(const std::string &vcardUid) const;
	// Read-only snapshot of the vCard UIDs currently awaiting a conflict decision - lets Desktop
	// (or any other API consumer) find pending conflicts it wasn't around to see the original
	// sync_conflict_detected callback for (a different contact/page was open, or several
	// conflicts arrived at once) instead of relying solely on that one-shot callback. See
	// INTEGRATION-TEST-NOTES.md section 58/59. Not persisted - same lifetime as mPendingConflicts.
	std::list<std::string> getPendingConflictUids() const;
	// Which operation (Put/Delete) the pending conflict for this UID was reported with - lets a
	// caller that already knows a UID is pending (via getPendingConflictUids() above) also learn
	// which kind of conflict it is, e.g. to pick the right dialog wording, without needing the
	// full PendingConflict struct exposed. Defensive default (Put) for an unknown/not-pending UID,
	// same fallback convention as Friend::getNeedsPushOperation(). See INTEGRATION-TEST-NOTES.md
	// section 62.4/62.9.
	LinphoneFriendListSyncConflictOperation getPendingConflictOperation(const std::string &vcardUid) const;
	// The exact Friend object a pending conflict for this UID was reported for - the same
	// shared_ptr stored in mPendingConflicts at reportSyncConflict() time, still the one in
	// mFriendsList. Deliberately NOT implemented via findFriendByRefKey(vcardUid): ref_key is an
	// unrelated, separately-assigned field (Friend::setRefKey()/mFriendsMapByRefKey) that is not
	// guaranteed to equal, or even be derived from, the vCard UID for every Friend (e.g. it can be
	// left empty by a DB round-trip - see INTEGRATION-TEST-NOTES.md section 101) - so looking a
	// pending conflict's Friend up that way can spuriously fail even though the exact Friend
	// pointer is right here in mPendingConflicts. Returns null if there is no pending conflict for
	// this UID, same convention as getPendingConflictOperation()'s defensive default.
	std::shared_ptr<Friend> getPendingConflictFriend(const std::string &vcardUid) const;

	const std::string &getRevision() const {
		return mRevision;
	}

	void setIsReadOnly(bool isReadOnly);
	bool isReadOnly() const;

private:
	LinphoneFriendListStatus addFriend(const std::shared_ptr<Friend> &lf, bool synchronize);
	void closeSubscriptions();
	std::string createResourceListXml() const;
	std::shared_ptr<Friend> findFriendByIncSubscribe(SalOp *op) const;
	std::shared_ptr<Friend> findFriendByOutSubscribe(SalOp *op) const;
	std::shared_ptr<Friend> findFriendByPhoneNumber(const std::shared_ptr<Account> &account,
	                                                const std::string &normalizedPhoneNumber) const;
	std::shared_ptr<Address> getRlsAddressWithCoreFallback() const;
	bool hasSubscribeInactive() const;
	LinphoneFriendListStatus importFriend(const std::shared_ptr<Friend> &lf, bool synchronize);
	LinphoneStatus importFriendsFromVcard4(const std::list<std::shared_ptr<Vcard>> &vcards);
	void invalidateFriendsMaps();
	void invalidateSubscriptions();
	void notifyPresenceReceived(const std::shared_ptr<const Content> &content);
	void parseMultipartRelatedBody(const std::shared_ptr<const Content> &content, const std::string &firstPartBody);
	void deleteFriend(const std::shared_ptr<Friend> &lf, bool removeFromServer);
	LinphoneFriendListStatus removeFriend(const std::shared_ptr<Friend> &lf, bool removeFromServer);
	void removeFriends(bool removeFromServer);
	void removeFromDb();
	void saveInDb();
	void sendListSubscription();
	void sendListSubscriptionWithBody(const std::shared_ptr<Address> &address);
	void sendListSubscriptionWithoutBody(const std::shared_ptr<Address> &address);
	void setFriends(const std::list<std::shared_ptr<Friend>> &friends);
	void syncBctbxFriends() const;
	void updateSubscriptions();

	static void
	subscriptionStateChanged(LinphoneCore *lc, const std::shared_ptr<Event> event, LinphoneSubscriptionState state);
#ifdef VCARD_ENABLED
	void createCardDavContextIfNotDoneYet();
	void carddavCreated(const std::shared_ptr<Friend> &f);
	void carddavDone(bool success, const std::string &msg);
	void carddavRemoved(const std::shared_ptr<Friend> &f);
	void carddavUpdated(const std::shared_ptr<Friend> &newFriend, const std::shared_ptr<Friend> &oldFriend);

	// A CardDAV PUT or DELETE got HTTP 412 Precondition Failed: the server's copy changed since we
	// last saw it. Neither side is touched automatically - both versions are held here until
	// resolveSyncConflict() is called with the user's choice. Presence/absence of an entry in
	// mPendingConflicts *is* the pending/resolved state, there is no separate status field.
	struct PendingConflict {
		std::shared_ptr<Friend> localFriend;  // unchanged, still the one in mFriendsList
		std::shared_ptr<Vcard> serverVcard;   // fetched via a non-replacing probe; null if the server
		                                      // no longer has this contact at all (deleted server-side)
		std::string serverEtag;               // empty iff serverVcard is null
		LinphoneFriendListSyncConflictOperation operation;
	};
	// Reports (or refreshes, if one is already pending for this UID) a sync conflict and fires the
	// sync conflict detected callback. Called by CardDAVContext once the non-replacing probe for the
	// server's current version has completed (successfully or not - a failed/empty probe still
	// reports the conflict, with serverVcard left null, rather than silently dropping it).
	void reportSyncConflict(const std::shared_ptr<Friend> &f,
	                        const std::shared_ptr<Vcard> &serverVcard,
	                        const std::string &serverEtag,
	                        LinphoneFriendListSyncConflictOperation operation);
	void clearPendingConflict(const std::string &vcardUid);
	// If a conflict is already pending for this UID, refreshes its serverVcard/serverEtag with a
	// server state observed via the *regular* sync pull (vcardsPulled(), not the dedicated conflict
	// probe) and re-fires the callback, returning true - the caller must then skip applying that
	// pulled state (carddavUpdated()/carddavCreated()) for this entry, so an unresolved conflict is
	// re-detected on every sync instead of being silently resolved in the server's favor the moment
	// any regular sync happens to touch it. Returns false (nothing done) if there is no pending
	// conflict for this UID, so the caller's normal apply path can proceed unchanged.
	bool refreshPendingConflictIfAny(const std::string &vcardUid,
	                                 const std::shared_ptr<Vcard> &serverVcard,
	                                 const std::string &serverEtag);
	// Fires contact_push_succeeded (INTEGRATION-TEST-NOTES.md section 103) - the counterpart to
	// reportSyncConflict() above for the non-conflict outcome. Called by CardDAVContext right
	// after a PUT for this Friend is confirmed successful (2xx). Does not touch
	// mPendingConflicts/needsPush itself - purely a notification, same "no new bookkeeping"
	// principle as getPendingConflictUids().
	void notifyContactPushSucceeded(const std::shared_ptr<Friend> &f);
#endif

	std::shared_ptr<Event> mEvent;
	std::string mDisplayName;
	std::string mRlsUri; // This field must be kept in sync with mRlsAddr
	std::shared_ptr<Address> mRlsAddr;
	mutable ListHolder<Friend> mFriendsList;
	std::map<std::string, std::shared_ptr<Friend>> mFriendsMapByRefKey;
	std::multimap<std::string, std::shared_ptr<Friend>> mFriendsMapByUri;
	std::array<unsigned char, 16> *mContentDigest = nullptr;
	int mExpectedNotificationVersion;
	long long mStorageId = -1;
	std::string mUri;
	std::list<std::shared_ptr<Friend>> mDirtyFriendsToUpdate;
	bctbx_list_t *mBctbxDirtyFriendsToUpdate = nullptr; // This field must be kept in sync with mDirtyFriendsToUpdate
#if VCARD_ENABLED
	std::map<std::string /* vCard UID */, PendingConflict> mPendingConflicts;
#endif
	std::string mRevision = "";
	bool mSubscriptionsEnabled = false;
	bool mBodylessSubscription = false;
	LinphoneFriendListType mType = LinphoneFriendListTypeDefault;
	bool mStoreInDb = false;
	bool mInhibitDbStorage = false;
#if VCARD_ENABLED
	std::shared_ptr<CardDAVContext> mCardDavContext;
#endif
	bool mIsReadOnly = false;
};

class FriendListCbs : public bellesip::HybridObject<LinphoneFriendListCbs, FriendListCbs>, public Callbacks {
public:
	// Getters
	LinphoneFriendListCbsContactCreatedCb getContactCreated() const;
	LinphoneFriendListCbsContactDeletedCb getContactDeleted() const;
	LinphoneFriendListCbsContactUpdatedCb getContactUpdated() const;
	LinphoneFriendListCbsPresenceReceivedCb getPresenceReceived() const;
	LinphoneFriendListCbsNewSipAddressDiscoveredCb getNewlyDiscoveredSipAddress() const;
	LinphoneFriendListCbsSyncStateChangedCb getSyncStatusChanged() const;
	LinphoneFriendListCbsSyncConflictDetectedCb getSyncConflictDetected() const;
	LinphoneFriendListCbsContactPushSucceededCb getContactPushSucceeded() const;

	// Setters
	void setContactCreated(LinphoneFriendListCbsContactCreatedCb cb);
	void setContactDeleted(LinphoneFriendListCbsContactDeletedCb cb);
	void setContactUpdated(LinphoneFriendListCbsContactUpdatedCb cb);
	void setPresenceReceived(LinphoneFriendListCbsPresenceReceivedCb cb);
	void setNewlyDiscoveredSipAddress(LinphoneFriendListCbsNewSipAddressDiscoveredCb cb);
	void setSyncStatusChanged(LinphoneFriendListCbsSyncStateChangedCb cb);
	void setSyncConflictDetected(LinphoneFriendListCbsSyncConflictDetectedCb cb);
	void setContactPushSucceeded(LinphoneFriendListCbsContactPushSucceededCb cb);

private:
	LinphoneFriendListCbsContactCreatedCb mContactCreatedCb = nullptr;
	LinphoneFriendListCbsContactDeletedCb mContactDeletedCb = nullptr;
	LinphoneFriendListCbsContactUpdatedCb mContactUpdatedCb = nullptr;
	LinphoneFriendListCbsPresenceReceivedCb mPresenceReceivedCb = nullptr;
	LinphoneFriendListCbsNewSipAddressDiscoveredCb mNewSipAddressDiscoveredCb = nullptr;
	LinphoneFriendListCbsSyncStateChangedCb mSyncStatusChangedCb = nullptr;
	LinphoneFriendListCbsSyncConflictDetectedCb mSyncConflictDetectedCb = nullptr;
	LinphoneFriendListCbsContactPushSucceededCb mContactPushSucceededCb = nullptr;
};

LINPHONE_END_NAMESPACE

#endif // ifndef _L_FRIEND_LIST_H_
