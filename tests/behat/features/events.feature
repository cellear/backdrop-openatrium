@api
Feature: Events calendar
  In order to plan meetings
  As a space member
  I need to create events and see them in the space calendar

  Background:
    Given users:
      | name       | mail                   |
      | oa_planner | oa_planner@example.com |
    And spaces:
      | title     | visibility |
      | Events Co | public     |
    And "oa_planner" is a member of the space "Events Co"
    And the "Calendar Section" section "Calendar" in "Events Co"

  Scenario: A member creates an event
    Given I am logged in as "oa_planner"
    When I visit the node "Events Co"
    And I visit "node/add/oa-event"
    And I fill in "Title" with "Quarterly review"
    And I select "Calendar" from "Section"
    And I fill in "field_oa_date[und][0][value][date]" with "Jan 15 2027"
    And I fill in "field_oa_date[und][0][value][time]" with "10:00am"
    And I fill in "field_oa_date[und][0][value2][date]" with "Jan 15 2027"
    And I fill in "field_oa_date[und][0][value2][time]" with "11:00am"
    And I fill in "Location" with "Room 101"
    And I press "Publish"
    Then I should see "Event Quarterly review has been created."
    And I should see "Room 101"
    And I should see "Friday, Jan 15, 2027"
    And I should see "10:00AM - 11:00AM"

  Scenario: The calendar section shows the event
    Given I am logged in as "oa_planner"
    When I visit the node "Events Co"
    And I visit "node/add/oa-event"
    And I fill in "Title" with "Team offsite"
    And I select "Calendar" from "Section"
    And I fill in "field_oa_date[und][0][value][date]" with "Feb 3 2027"
    And I fill in "field_oa_date[und][0][value][time]" with "09:00am"
    And I fill in "field_oa_date[und][0][value2][date]" with "Feb 3 2027"
    And I fill in "field_oa_date[und][0][value2][time]" with "05:00pm"
    And I press "Publish"
    And I visit the node "Calendar"
    Then I should see "Team offsite" in the ".fullcalendar-content" element
    And I should see "Upcoming Events"

  Scenario: An event can be exported to iCal
    Given I am logged in as "oa_planner"
    When I visit the node "Events Co"
    And I visit "node/add/oa-event"
    And I fill in "Title" with "Board meeting"
    And I select "Calendar" from "Section"
    And I fill in "field_oa_date[und][0][value][date]" with "Mar 1 2027"
    And I fill in "field_oa_date[und][0][value][time]" with "02:00pm"
    And I fill in "field_oa_date[und][0][value2][date]" with "Mar 1 2027"
    And I fill in "field_oa_date[und][0][value2][time]" with "03:00pm"
    And I press "Publish"
    And I visit "calendar/%/export.ics" for the node "Board meeting"
    Then the response should contain "BEGIN:VEVENT"
    And the response should contain "SUMMARY:Board meeting"
