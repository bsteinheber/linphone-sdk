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

#ifndef L_C_FRIEND_LIST_H_
#define L_C_FRIEND_LIST_H_

#include "linphone/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @addtogroup group_contacts
 * @{
 */

/**
 * Acquire a reference to the friend list.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @return The same #LinphoneFriendList object. @notnil
 **/
LINPHONE_PUBLIC LinphoneFriendList *linphone_friend_list_ref(LinphoneFriendList *friend_list);

/**
 * Release reference to the friend list.
 * @param friend_list #LinphoneFriendList object. @notnil
 **/
LINPHONE_PUBLIC void linphone_friend_list_unref(LinphoneFriendList *friend_list);

/**
 * Retrieve the user pointer associated with the friend list.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @return The user pointer associated with the friend list. @maybenil
 **/
LINPHONE_PUBLIC void *linphone_friend_list_get_user_data(const LinphoneFriendList *friend_list);

/**
 * Assign a user pointer to the friend list.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param user_data The user pointer to associate with the friend list. @maybenil
 **/
LINPHONE_PUBLIC void linphone_friend_list_set_user_data(LinphoneFriendList *friend_list, void *user_data);

/**
 * Assign a friend list type to the friend list
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param type #LinphoneFriendListType to assign
 **/
LINPHONE_PUBLIC void linphone_friend_list_set_type(LinphoneFriendList *friend_list, LinphoneFriendListType type);

/**
 * Get the #LinphoneFriendListType of a friend list
 * @param friend_list #LinphoneFriendList object. @notnil
 **/
LINPHONE_PUBLIC LinphoneFriendListType linphone_friend_list_get_type(LinphoneFriendList *friend_list);

/**
 * Get the display name of the friend list.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @return The display name of the friend list. @maybenil
 **/
LINPHONE_PUBLIC const char *linphone_friend_list_get_display_name(const LinphoneFriendList *friend_list);

/**
 * Set the display name of the friend list.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param display_name The new display name of the friend list. @maybenil
 **/
LINPHONE_PUBLIC void linphone_friend_list_set_display_name(LinphoneFriendList *friend_list, const char *display_name);

/**
 * Get the RLS (Resource List Server) URI associated with the friend list to subscribe to these friends presence.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @return The RLS URI associated with the friend list. @maybenil
 * @deprecated 27/10/2020. Use linphone_friend_list_get_rls_address() instead.
 **/
LINPHONE_PUBLIC const char *linphone_friend_list_get_rls_uri(const LinphoneFriendList *friend_list);

/**
 * Set the RLS (Resource List Server) URI associated with the friend list to subscribe to these friends presence.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param rls_uri The RLS URI to associate with the friend list. @maybenil
 * @deprecated 27/10/2020. Use linphone_friend_list_set_rls_address() instead.
 **/
LINPHONE_PUBLIC void linphone_friend_list_set_rls_uri(LinphoneFriendList *friend_list, const char *rls_uri);

/**
 * Get the RLS (Resource List Server) URI associated with the friend list to subscribe to these friends presence.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @return The RLS URI as #LinphoneAddress associated with the friend list. @maybenil
 **/
LINPHONE_PUBLIC LinphoneAddress *linphone_friend_list_get_rls_address(const LinphoneFriendList *friend_list);

/**
 * Set the RLS (Resource List Server) URI associated with the friend list to subscribe to these friends presence.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param rls_addr The RLS URI to associate with the friend list. @maybenil
 **/
LINPHONE_PUBLIC void linphone_friend_list_set_rls_address(LinphoneFriendList *friend_list,
                                                          const LinphoneAddress *rls_addr);

/**
 * Add a friend to a friend list. If or when a remote CardDAV server will be attached to the list, the friend will be
 *sent to the server.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param linphone_friend #LinphoneFriend object to add to the friend list. @notnil
 * @return #LinphoneFriendListOK if successfully added, #LinphoneFriendListInvalidFriend if the friend is not valid.
 **/
LINPHONE_PUBLIC LinphoneFriendListStatus linphone_friend_list_add_friend(LinphoneFriendList *friend_list,
                                                                         LinphoneFriend *linphone_friend);

/**
 * Add a friend to a friend list. The friend will never be sent to a remote CardDAV server.
 * Warning! #LinphoneFriend added this way will be removed on the next synchronization, and the callback
 *contact_deleted will be called.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param linphone_friend #LinphoneFriend object to add to the friend list. @notnil
 * @return #LinphoneFriendListOK if successfully added, #LinphoneFriendListInvalidFriend if the friend is not valid.
 **/
LINPHONE_PUBLIC LinphoneFriendListStatus linphone_friend_list_add_local_friend(LinphoneFriendList *friend_list,
                                                                               LinphoneFriend *linphone_friend);

/**
 * Remove a friend from a friend list.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param linphone_friend #LinphoneFriend object to remove from the friend list. @notnil
 * @return #LinphoneFriendListOK if removed successfully, #LinphoneFriendListNonExistentFriend if the friend is not in
 *the list.
 **/
LINPHONE_PUBLIC LinphoneFriendListStatus linphone_friend_list_remove_friend(LinphoneFriendList *friend_list,
                                                                            LinphoneFriend *linphone_friend);
/**
 * Synchronize a local friendlist with another list of friends.
 * All friends in common will be updated using the data from the source friends.
 * Missing friends from the source friends will be added. Extra friends from the local friendlist will be removed.
 * @param friend_list #LinphoneFriendList object that will be changed. @notnil
 * @param source_friends the list of #LinphoneFriend whose data will be copied. (not a #LinphoneFriendList !)
 * \bctbx_list{LinphoneFriend} @notnil
 * @return true if the friendlist has been modified, false if no change happened
 **/
LINPHONE_PUBLIC bool_t linphone_friend_list_synchronize_friends_with(LinphoneFriendList *friend_list,
                                                                     const bctbx_list_t *source_friends);

/**
 * Retrieves the list of #LinphoneFriend from this LinphoneFriendList.
 * @param friend_list #LinphoneFriendList object @notnil
 * @return A list of #LinphoneFriend \bctbx_list{LinphoneFriend} @maybenil
 */
LINPHONE_PUBLIC const bctbx_list_t *linphone_friend_list_get_friends(const LinphoneFriendList *friend_list);

/**
 * Find a friend in the friend list using a LinphoneAddress.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param address #LinphoneAddress object of the friend we want to search for. @notnil
 * @return A #LinphoneFriend if found, NULL otherwise. @maybenil
 **/
LINPHONE_PUBLIC LinphoneFriend *linphone_friend_list_find_friend_by_address(const LinphoneFriendList *friend_list,
                                                                            const LinphoneAddress *address);

/**
 * Find a friend in the friend list using a phone number.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param phone_number a string of the phone number for which we want to find a friend. @notnil
 * @return A #LinphoneFriend if found, NULL otherwise. @maybenil
 **/
LINPHONE_PUBLIC LinphoneFriend *linphone_friend_list_find_friend_by_phone_number(const LinphoneFriendList *friend_list,
                                                                                 const char *phone_number);

/**
 * Find all friends in the friend list using a LinphoneAddress.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param address #LinphoneAddress object of the friends we want to search for. @notnil
 * @return A list of #LinphoneFriend if found, NULL otherwise. \bctbx_list{LinphoneFriend} @maybenil
 **/
LINPHONE_PUBLIC bctbx_list_t *linphone_friend_list_find_friends_by_address(const LinphoneFriendList *friend_list,
                                                                           const LinphoneAddress *address);

/**
 * Find a friend in the friend list using an URI string.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param uri A string containing the URI of the friend we want to search for. @notnil
 * @return A #LinphoneFriend if found, NULL otherwise. @maybenil
 **/
LINPHONE_PUBLIC LinphoneFriend *linphone_friend_list_find_friend_by_uri(const LinphoneFriendList *friend_list,
                                                                        const char *uri);

/**
 * Find all friends in the friend list using an URI string.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param uri A string containing the URI of the friends we want to search for. @notnil
 * @return A list of #LinphoneFriend if found, NULL otherwise. \bctbx_list{LinphoneFriend} @maybenil
 **/
LINPHONE_PUBLIC bctbx_list_t *linphone_friend_list_find_friends_by_uri(const LinphoneFriendList *friend_list,
                                                                       const char *uri);

/**
 * Find a friend in the friend list using a ref key.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param ref_key The ref key string of the friend we want to search for. @notnil
 * @return A #LinphoneFriend if found, NULL otherwise. @maybenil
 **/
LINPHONE_PUBLIC LinphoneFriend *linphone_friend_list_find_friend_by_ref_key(const LinphoneFriendList *friend_list,
                                                                            const char *ref_key);

/**
 * Update presence subscriptions for the entire list. Calling this function is necessary when list subscriptions are
 *enabled, ie when a RLS presence server is used.
 * @param friend_list the #LinphoneFriendList @notnil
 **/
LINPHONE_PUBLIC void linphone_friend_list_update_subscriptions(LinphoneFriendList *friend_list);

/**
 * Notify our presence to all the friends in the friend list that have subscribed to our presence directly (not using a
 *RLS).
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param presence #LinphonePresenceModel object. @notnil
 **/
LINPHONE_PUBLIC void linphone_friend_list_notify_presence(LinphoneFriendList *friend_list,
                                                          LinphonePresenceModel *presence);

/**
 * Get the URI associated with the friend list.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @return The URI associated with the friend list. @maybenil
 **/
LINPHONE_PUBLIC const char *linphone_friend_list_get_uri(const LinphoneFriendList *friend_list);

/**
 * Set the URI associated with the friend list.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param uri The URI to associate with the friend list. @maybenil
 **/
LINPHONE_PUBLIC void linphone_friend_list_set_uri(LinphoneFriendList *friend_list, const char *uri);

/**
 * Get wether the subscription of the friend list is bodyless or not.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @return Wether the subscription of the friend list is bodyless or not.
 **/
LINPHONE_PUBLIC bool_t linphone_friend_list_is_subscription_bodyless(const LinphoneFriendList *friend_list);

/**
 * Set wether the subscription of the friend list is bodyless or not.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param bodyless boolean telling if the subscription of the friend list is bodyless or not.
 **/
LINPHONE_PUBLIC void linphone_friend_list_set_subscription_bodyless(LinphoneFriendList *friend_list, bool_t bodyless);

/**
 * Sets the revision from the last synchronization.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param revision The revision. @maybenil
 * @warning before 5.4.0 release revision was an int, it's now a string.
 */
LINPHONE_PUBLIC void linphone_friend_list_update_revision(LinphoneFriendList *friend_list, const char *revision);

/**
 * Adds the #LinphoneFriendListCbs object associated with a LinphoneFriendList.
 * @param friend_list #LinphoneFriendList object @notnil
 * @param cbs The current #LinphoneFriendListCbs object to be added to the LinphoneFriendList. @notnil
 **/
LINPHONE_PUBLIC void linphone_friend_list_add_callbacks(LinphoneFriendList *friend_list, LinphoneFriendListCbs *cbs);

/**
 * Removes the #LinphoneFriendListCbs object associated with a LinphoneFriendList.
 * @param friend_list #LinphoneFriendList object @notnil
 * @param cbs The current #LinphoneFriendListCbs object to be remove from the LinphoneFriendList. @notnil
 **/
LINPHONE_PUBLIC void linphone_friend_list_remove_callbacks(LinphoneFriendList *friend_list, LinphoneFriendListCbs *cbs);

/**
 * Get the current #LinphoneFriendListCbs object associated with a LinphoneFriendList.
 * @param friend_list #LinphoneFriendList object @notnil
 * @return The current #LinphoneFriendListCbs object associated with the LinphoneFriendList. @maybenil
 **/
LINPHONE_PUBLIC LinphoneFriendListCbs *
linphone_friend_list_get_current_callbacks(const LinphoneFriendList *friend_list);

/**
 * Acquire a reference to a #LinphoneFriendListCbs object.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @return The same #LinphoneFriendListCbs object.
 **/
LINPHONE_PUBLIC LinphoneFriendListCbs *linphone_friend_list_cbs_ref(LinphoneFriendListCbs *cbs);

/**
 * Release a reference to a #LinphoneFriendListCbs object.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 **/
LINPHONE_PUBLIC void linphone_friend_list_cbs_unref(LinphoneFriendListCbs *cbs);

/**
 * Retrieve the user pointer associated with a #LinphoneFriendListCbs object.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @return The user pointer associated with the #LinphoneFriendListCbs object. @maybenil
 **/
LINPHONE_PUBLIC void *linphone_friend_list_cbs_get_user_data(const LinphoneFriendListCbs *cbs);

/**
 * Assign a user pointer to a #LinphoneFriendListCbs object.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @param user_data The user pointer to associate with the #LinphoneFriendListCbs object. @maybenil
 **/
LINPHONE_PUBLIC void linphone_friend_list_cbs_set_user_data(LinphoneFriendListCbs *cbs, void *user_data);

/**
 * Get the contact created callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @return The current contact created callback.
 **/
LINPHONE_PUBLIC LinphoneFriendListCbsContactCreatedCb
linphone_friend_list_cbs_get_contact_created(const LinphoneFriendListCbs *cbs);

/**
 * Set the contact created callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @param cb The contact created to be used.
 **/
LINPHONE_PUBLIC void linphone_friend_list_cbs_set_contact_created(LinphoneFriendListCbs *cbs,
                                                                  LinphoneFriendListCbsContactCreatedCb cb);

/**
 * Get the contact deleted callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @return The current contact deleted callback.
 **/
LINPHONE_PUBLIC LinphoneFriendListCbsContactDeletedCb
linphone_friend_list_cbs_get_contact_deleted(const LinphoneFriendListCbs *cbs);

/**
 * Set the contact deleted callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @param cb The contact deleted to be used.
 **/
LINPHONE_PUBLIC void linphone_friend_list_cbs_set_contact_deleted(LinphoneFriendListCbs *cbs,
                                                                  LinphoneFriendListCbsContactDeletedCb cb);

/**
 * Get the contact updated callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @return The current contact updated callback.
 **/
LINPHONE_PUBLIC LinphoneFriendListCbsContactUpdatedCb
linphone_friend_list_cbs_get_contact_updated(const LinphoneFriendListCbs *cbs);

/**
 * Set the contact updated callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @param cb The contact updated to be used.
 **/
LINPHONE_PUBLIC void linphone_friend_list_cbs_set_contact_updated(LinphoneFriendListCbs *cbs,
                                                                  LinphoneFriendListCbsContactUpdatedCb cb);

/**
 * Get the sync status changed callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @return The current sync status changedcallback.
 **/
LINPHONE_PUBLIC LinphoneFriendListCbsSyncStateChangedCb
linphone_friend_list_cbs_get_sync_status_changed(const LinphoneFriendListCbs *cbs);

/**
 * Set the contact updated callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @param cb The sync status changed to be used.
 **/
LINPHONE_PUBLIC void linphone_friend_list_cbs_set_sync_status_changed(LinphoneFriendListCbs *cbs,
                                                                      LinphoneFriendListCbsSyncStateChangedCb cb);

/**
 * Get the sync conflict detected callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @return The current sync conflict detected callback.
 **/
LINPHONE_PUBLIC LinphoneFriendListCbsSyncConflictDetectedCb
linphone_friend_list_cbs_get_sync_conflict_detected(const LinphoneFriendListCbs *cbs);

/**
 * Set the sync conflict detected callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @param cb The sync conflict detected callback to be used.
 **/
LINPHONE_PUBLIC void linphone_friend_list_cbs_set_sync_conflict_detected(LinphoneFriendListCbs *cbs,
                                                                         LinphoneFriendListCbsSyncConflictDetectedCb cb);

/**
 * Get the contact push succeeded callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @return The current contact push succeeded callback.
 **/
LINPHONE_PUBLIC LinphoneFriendListCbsContactPushSucceededCb
linphone_friend_list_cbs_get_contact_push_succeeded(const LinphoneFriendListCbs *cbs);

/**
 * Set the contact push succeeded callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @param cb The contact push succeeded callback to be used.
 **/
LINPHONE_PUBLIC void
linphone_friend_list_cbs_set_contact_push_succeeded(LinphoneFriendListCbs *cbs,
                                                    LinphoneFriendListCbsContactPushSucceededCb cb);

/**
 * Get the presence received callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @return The current presence received callback.
 **/
LINPHONE_PUBLIC LinphoneFriendListCbsPresenceReceivedCb
linphone_friend_list_cbs_get_presence_received(const LinphoneFriendListCbs *cbs);

/**
 * Set the presence received callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @param cb The presence received callback to be used.
 **/
LINPHONE_PUBLIC void linphone_friend_list_cbs_set_presence_received(LinphoneFriendListCbs *cbs,
                                                                    LinphoneFriendListCbsPresenceReceivedCb cb);

/**
 * Get the new SIP address discovered callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @return The current new SIP address discovered callback.
 **/
LINPHONE_PUBLIC LinphoneFriendListCbsNewSipAddressDiscoveredCb
linphone_friend_list_cbs_get_new_sip_address_discovered(const LinphoneFriendListCbs *cbs);

/**
 * Set the new SIP address discovered callback.
 * @param cbs #LinphoneFriendListCbs object. @notnil
 * @param cb The new SIP address discovered callback to be used.
 **/
LINPHONE_PUBLIC void
linphone_friend_list_cbs_set_new_sip_address_discovered(LinphoneFriendListCbs *cbs,
                                                        LinphoneFriendListCbsNewSipAddressDiscoveredCb cb);

/**
 * Starts a CardDAV synchronization using value set using linphone_friend_list_set_uri.
 * @param friend_list #LinphoneFriendList object. @notnil
 */
LINPHONE_PUBLIC void linphone_friend_list_synchronize_friends_from_server(LinphoneFriendList *friend_list);

/**
 * Goes through all the #LinphoneFriend that are dirty and does a CardDAV PUT to update the server.
 * @param friend_list #LinphoneFriendList object. @notnil
 */
LINPHONE_PUBLIC void linphone_friend_list_update_dirty_friends(LinphoneFriendList *friend_list);

/**
 * Resolves a pending CardDAV synchronization conflict (as reported by the sync conflict detected
 * callback) for a given contact, according to the user's choice.
 *
 * If use_local_version is true, the local contact's content is re-sent to the server (as a PUT, or
 * re-tried as a DELETE for a deletion conflict) using the current server ETag that was fetched when
 * the conflict was detected, so the request cannot fail again on a now-outdated precondition. If it
 * still fails (the server changed again in the meantime), the conflict is kept open with the
 * refreshed server version and the sync conflict detected callback fires again; nothing is retried
 * automatically.
 *
 * If use_local_version is false, the server's version fetched when the conflict was detected is
 * applied locally (replacing the local contact, or recreating it if it had been locally deleted),
 * and nothing is sent back to the server.
 *
 * Has no effect if there is no pending conflict for this contact.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param linphone_friend The local #LinphoneFriend with the pending conflict. @notnil
 * @param use_local_version Whether to keep the local version (true) or the server's version (false).
 */
LINPHONE_PUBLIC void linphone_friend_list_resolve_sync_conflict(LinphoneFriendList *friend_list,
                                                                 LinphoneFriend *linphone_friend,
                                                                 bool_t use_local_version);

/**
 * Returns the vCard UIDs of contacts that currently have a pending CardDAV synchronization
 * conflict (reported through the sync conflict detected callback, not yet resolved via
 * linphone_friend_list_resolve_sync_conflict() nor deferred/dismissed and later re-detected).
 * Lets an application find pending conflicts it wasn't around to see the original callback for -
 * e.g. because a different contact or a different page was shown at the time, or because several
 * conflicts were reported while it was doing something else - instead of relying solely on that
 * one-shot callback. Not persisted across a restart; reflects only the current session's state.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @return A list of vCard UID strings \bctbx_list{const char *} @maybenil
 */
LINPHONE_PUBLIC bctbx_list_t *linphone_friend_list_get_pending_conflict_uids(const LinphoneFriendList *friend_list);

/**
 * Returns which CardDAV operation (upload/edit or delete) the pending synchronization conflict
 * for a given vCard UID was detected on - use together with
 * linphone_friend_list_get_pending_conflict_uids() to learn more about a UID it already reported
 * as pending, e.g. to pick the right conflict dialog wording, without needing the full internal
 * conflict state exposed.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param vcard_uid The vCard UID to look up, as returned by
 * linphone_friend_list_get_pending_conflict_uids(). @notnil
 * @return The operation the pending conflict was reported with, or
 * #LinphoneFriendListSyncConflictOperationPut as a defensive default if there is no pending
 * conflict for this UID.
 */
LINPHONE_PUBLIC LinphoneFriendListSyncConflictOperation
linphone_friend_list_get_pending_conflict_operation(const LinphoneFriendList *friend_list, const char *vcard_uid);

/**
 * Returns the #LinphoneFriend a pending synchronization conflict for a given vCard UID was
 * reported for - use together with linphone_friend_list_get_pending_conflict_uids() to resolve a
 * UID it already reported as pending to the actual contact, e.g. to show it in a conflict
 * resolution dialog. Deliberately not the same as
 * linphone_friend_list_find_friend_by_ref_key(): a #LinphoneFriend's ref_key is an unrelated,
 * separately-assigned field that is not guaranteed to equal, or even be derived from, its vCard
 * UID, so that lookup can fail to find a contact this function still resolves correctly.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @param vcard_uid The vCard UID to look up, as returned by
 * linphone_friend_list_get_pending_conflict_uids(). @notnil
 * @return The #LinphoneFriend the pending conflict was reported for, or NULL if there is no
 * pending conflict for this UID. @maybenil
 */
LINPHONE_PUBLIC LinphoneFriend *linphone_friend_list_get_pending_conflict_friend(const LinphoneFriendList *friend_list,
                                                                                 const char *vcard_uid);

/**
 * Returns the #LinphoneCore object attached to this LinphoneFriendList.
 * @param friend_list #LinphoneFriendList object. @notnil
 * @return a #LinphoneCore object @maybenil
 */
LINPHONE_PUBLIC LinphoneCore *linphone_friend_list_get_core(const LinphoneFriendList *friend_list);

/**
 * Creates and adds #LinphoneFriend objects to #LinphoneFriendList from a file that contains the vCard(s) to parse
 * @param friend_list the #LinphoneFriendList object @notnil
 * @param vcard_file the path to a file that contains the vCard(s) to parse @notnil
 * @return the amount of linphone friends created
 */
LINPHONE_PUBLIC int linphone_friend_list_import_friends_from_vcard4_file(LinphoneFriendList *friend_list,
                                                                         const char *vcard_file);

/**
 * Creates and adds #LinphoneFriend objects to #LinphoneFriendList from a buffer that contains the vCard(s) to parse
 * @param friend_list the #LinphoneFriendList object @notnil
 * @param vcard_buffer the buffer that contains the vCard(s) to parse @notnil
 * @return the amount of linphone friends created
 */
LINPHONE_PUBLIC int linphone_friend_list_import_friends_from_vcard4_buffer(LinphoneFriendList *friend_list,
                                                                           const char *vcard_buffer);

/**
 * Creates and export #LinphoneFriend objects from #LinphoneFriendList to a file using vCard 4 format
 * @param friend_list the #LinphoneFriendList object @notnil
 * @param vcard_file the path to a file that will contain the vCards @notnil
 */
LINPHONE_PUBLIC void linphone_friend_list_export_friends_as_vcard4_file(LinphoneFriendList *friend_list,
                                                                        const char *vcard_file);

/**
 * Enable subscription to NOTIFYs
 * @param friend_list the #LinphoneFriendList object @notnil
 * @param enabled should subscription be enabled or not
 */
LINPHONE_PUBLIC void linphone_friend_list_enable_subscriptions(LinphoneFriendList *friend_list, bool_t enabled);

/**
 * Gets whether subscription to NOTIFYs are enabled or not
 * @param friend_list the #LinphoneFriendList object @notnil
 * @return Whether subscriptions are enabled or not
 */
LINPHONE_PUBLIC bool_t linphone_friend_list_subscriptions_enabled(LinphoneFriendList *friend_list);

/**
 * Gets whether this friend list and its friends will be stored in the database or not.
 * @param list the #LinphoneFriendList object @notnil
 * @return Whether the list and its friends will be saved in the database or not
 */
LINPHONE_PUBLIC bool_t linphone_friend_list_database_storage_enabled(const LinphoneFriendList *list);

/**
 * Sets whether this friend list and its friends will be stored in the database or not.
 * @param list the #LinphoneFriendList object @notnil
 * @param enable TRUE to enable this friend list storage in DB, FALSE to disable it.
 */
LINPHONE_PUBLIC void linphone_friend_list_enable_database_storage(LinphoneFriendList *list, bool_t enable);

/**
 * Gets whether this friend list is read only or not.
 * If it is, you won't be able to add/remove friends in/from it, nor to edit existing friends in it.
 * @param list the #LinphoneFriendList object @notnil
 * @return TRUE if this friend list is in read-only mode and thus can't be modified, FALSE otherwise.
 */
LINPHONE_PUBLIC bool_t linphone_friend_list_get_is_read_only(const LinphoneFriendList *list);

/**
 * Sets whether this friend list is read only or not.
 * If it is, you won't be able to add/remove friends in/from it, nor to edit existing friends in it.
 * @param list the #LinphoneFriendList object @notnil
 * @param read_only TRUE to make this friend list "read only", FALSE otherwise.
 */
LINPHONE_PUBLIC void linphone_friend_list_set_is_read_only(LinphoneFriendList *list, bool_t read_only);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* L_C_FRIEND_LIST_H_ */
